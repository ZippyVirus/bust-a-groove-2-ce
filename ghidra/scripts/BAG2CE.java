// Shared support for the BAG2 CE workflow scripts. Not a standalone script.
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.security.MessageDigest;
import java.util.*;
import com.google.gson.*;
import ghidra.app.script.GhidraScript;
import ghidra.framework.model.*;
import ghidra.program.model.listing.*;
import ghidra.util.task.TaskMonitor;

public final class BAG2CE {
    public static void enableLauncher(GhidraScript script) throws Exception {
        if(script.isRunningHeadless())return;
        // Retain GhidraMCP in the default CodeBrowser configuration so the
        // automatic launcher restores the connection after a full restart.
        ghidra.util.Swing.runNow(()->script.getState().getTool().saveTool());
    }
    public static final Gson JSON = new GsonBuilder().setPrettyPrinting().create();
    public static Path root(GhidraScript script) throws Exception {
        String[] args = script.getScriptArgs();
        Path p = args.length > 0 ? Paths.get(args[0]) : Paths.get(Files.readString(
            Paths.get(System.getProperty("user.home"), "ghidra_scripts", "BAG2CE_project.txt")).trim());
        if (!Files.isRegularFile(p.resolve("tools/ce_build.py")))
            throw new IOException("Cannot locate the BAG2 CE project: " + p);
        return p.toAbsolutePath().normalize();
    }
    public static JsonObject manifest(Path root) throws Exception {
        return JsonParser.parseString(Files.readString(root.resolve(
            "BAG2_build/generated/ghidra/workspace.json"))).getAsJsonObject();
    }
    public static String sha(byte[] bytes) throws Exception {
        return HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(bytes));
    }
    public static long base(JsonObject c) { return Long.parseLong(c.get("base").getAsString(),16); }
    public static Program program(Project project, JsonObject c, Object consumer, TaskMonitor monitor) throws Exception {
        DomainFile file = project.getProjectData().getFile(c.get("project_path").getAsString());
        if (file == null) throw new IOException("Open the BAG2CE project and run BAG2CE_Setup first: " + c.get("name"));
        Program p = (Program)file.getDomainObject(consumer, false, false, monitor);
        String expected = c.get("baseline_sha256").getAsString();
        if (!expected.equals(p.getOptions(Program.PROGRAM_INFO).getString("BAG2 CE baseline", ""))) {
            p.release(consumer);
            throw new IOException("Workspace/baseline mismatch for " + c.get("name"));
        }
        return p;
    }
    public static JsonObject component(JsonObject m, String name) throws Exception {
        for (JsonElement e : m.getAsJsonArray("components"))
            if (e.getAsJsonObject().get("name").getAsString().equals(name)) return e.getAsJsonObject();
        throw new IOException("Workspace has no component " + name);
    }
    public static JsonObject export(Project project, Path root, Object consumer, TaskMonitor monitor) throws Exception {
        return export(project,root,consumer,monitor,true);
    }
    public static JsonObject export(Project project, Path root, Object consumer, TaskMonitor monitor, boolean persist) throws Exception {
        if(!project.getName().equals("BAG2CE_Studio"))
            throw new IOException("Open BAG2CE_Studio before reviewing or exporting CE edits.");
        JsonObject m = manifest(root), edits = new JsonObject();
        edits.addProperty("schema", 1);
        edits.add("profile",m.get("profile").deepCopy());
        JsonArray changed = new JsonArray();
        for (JsonElement e : m.getAsJsonArray("components")) {
            monitor.checkCancelled();
            JsonObject c = e.getAsJsonObject();
            byte[] before = Files.readAllBytes(Paths.get(c.get("baseline").getAsString()));
            if (!sha(before).equals(c.get("baseline_sha256").getAsString()))
                throw new IOException("Baseline file changed: " + c.get("name"));
            Program p = program(project,c,consumer,monitor);
            // The workspace already has intentional code/data definitions. Avoid modal
            // first-open analysis prompts when MCP switches programs. This does not
            // mark the program analyzed or remove any existing analysis.
            byte[] after = new byte[before.length];
            try {
                if(persist) {
                    ghidra.program.util.GhidraProgramUtilities.markProgramNotToAskToAnalyze(p);
                    // GhidraScript can own an outer transaction on the active
                    // program. Saving it here fails even after our nested byte
                    // transaction ended. Export live bytes; save after the script.
                    if (p.isChanged() && p.getCurrentTransactionInfo()==null)
                        p.save("Save CE workspace edits and analysis prompt preference",monitor);
                    else if(p.isChanged() && consumer instanceof GhidraScript script)
                        script.println("Exporting live bytes; save after this script's transaction ends: "+p.getName());
                }
                long begin=base(c), end=begin+before.length;
                for (var block:p.getMemory().getBlocks()) {
                    if (block.isInitialized() && (block.getStart().getOffset()<begin || block.getEnd().getOffset()>=end))
                        throw new IOException("Added/moved memory blocks cannot be silently exported: "+c.get("name")+
                            ". This workspace supports edits within its existing disc-backed regions; new allocations require a mapped component.");
                }
                int count = p.getMemory().getBytes(p.getAddressFactory().getDefaultAddressSpace().getAddress(base(c)),after);
                if (count != after.length) throw new IOException("Incomplete program memory: " + c.get("name"));
            } finally { p.release(consumer); }
            JsonArray changes = new JsonArray();
            for (int i=0; i<before.length;) {
                if (before[i] == after[i]) { i++; continue; }
                int start=i++;
                while (i<before.length && before[i]!=after[i]) i++;
                JsonObject range = new JsonObject();
                range.addProperty("offset",start);
                range.addProperty("old",HexFormat.of().formatHex(Arrays.copyOfRange(before,start,i)));
                range.addProperty("new",HexFormat.of().formatHex(Arrays.copyOfRange(after,start,i)));
                changes.add(range);
            }
            // A packed component is always exported: the build must know it owns its stream
            // (and validate its loader) even when only the container was edited.
            boolean packed=c.getAsJsonObject("locator").get("kind").getAsString().equals("packed");
            if (changes.size()>0 || packed) {
                JsonObject out = c.deepCopy();
                out.remove("baseline"); out.remove("project_path"); out.remove("base");
                out.add("changes",changes); changed.add(out);
            }
        }
        edits.add("components",changed);
        if(!persist)return edits;
        Path target = root.resolve("patches/ghidra/edits.json");
        Files.createDirectories(target.getParent());
        Path temporary = target.resolveSibling("edits.json.tmp");
        Files.writeString(temporary,JSON.toJson(edits)+"\n",StandardCharsets.UTF_8);
        Files.move(temporary,target,StandardCopyOption.REPLACE_EXISTING,StandardCopyOption.ATOMIC_MOVE);
        return edits;
    }
    public static String review(JsonObject m, JsonObject edits) {
        StringBuilder text=new StringBuilder("BAG2 CE: changes since this Studio baseline\n\n");
        text.append("This compares live Ghidra bytes, including unsaved edits, with the preserved CE base.\n");
        text.append("It does not list older CE changes already present in that base.\n");
        text.append("Only byte edits change the disc. Names, comments and decompiler text are analysis.\n\n");
        long total=0; int ranges=0, components=0;
        for(JsonElement e:edits.getAsJsonArray("components")) {
            JsonObject c=e.getAsJsonObject();
            if(c.getAsJsonArray("changes").isEmpty())continue;
            components++;
            text.append(c.get("name").getAsString()).append("\n  Disc file: ").append(c.get("file").getAsString());
            text.append("\n  Archive mapping: ").append(c.get("locator")).append("\n");
            long address=0;
            for(JsonElement original:m.getAsJsonArray("components"))
                if(original.getAsJsonObject().get("name").equals(c.get("name"))) {address=base(original.getAsJsonObject());break;}
            for(JsonElement change:c.getAsJsonArray("changes")) {
                JsonObject r=change.getAsJsonObject();String old=r.get("old").getAsString(), replacement=r.get("new").getAsString();
                int offset=r.get("offset").getAsInt();total+=old.length()/2;ranges++;
                text.append(String.format("  RAM %08X, component +0x%X, %d bytes\n",address+offset,offset,old.length()/2));
                text.append("    Baseline: ").append(old).append("\n    Edited:   ").append(replacement).append("\n");
            }
            text.append("\n");
        }
        text.append(String.format("%d changed components; %d byte ranges; %d changed bytes.\n",components,ranges,total));
        return text.toString();
    }
    public static void build(GhidraScript script, Path root) throws Exception {
        JsonObject m = manifest(root);
        List<String> cmd = new ArrayList<>();
        cmd.add(m.get("python").getAsString());
        cmd.add(root.resolve("tools/ce_build.py").toString()); cmd.add("build");
        for (JsonElement exp : m.getAsJsonObject("profile").getAsJsonArray("experiments")) {
            cmd.add("--experiment");cmd.add(exp.getAsString());
        }
        ProcessBuilder pb = new ProcessBuilder(cmd).directory(root.toFile()).redirectErrorStream(true);
        pb.environment().put("PYTHONIOENCODING","utf-8");
        Process process = pb.start();
        try (BufferedReader output = process.inputReader(StandardCharsets.UTF_8)) {
            String line;
            while ((line=output.readLine())!=null) script.println(line);
        }
        if (process.waitFor()!=0) throw new IOException("Candidate build failed. See the Ghidra console.");
        script.println("Latest candidate built. Cold-boot it in DuckStation and leave candidate mounted. No memory card was replaced.");
    }
}
