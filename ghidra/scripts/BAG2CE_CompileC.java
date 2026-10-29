// Compile edited C tables and MIPS functions, import guarded bytes, optionally build.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Compile Edited C
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Program;
import ghidra.program.flatapi.FlatProgramAPI;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class BAG2CE_CompileC extends GhidraScript {
    // A reviewed static helper can live inside another compiled function's
    // slot. References from guarded compiled callers are relocated together;
    // references from retail/unowned code must still block a replacement.
    private boolean guardedCompiledCaller(Program p, JsonObject plan, String component,
            ghidra.program.model.address.Address source) throws Exception {
        var regions=plan.getAsJsonObject("functions").getAsJsonObject("regions");
        for(var entry:regions.entrySet()) {
            JsonObject r=entry.getValue().getAsJsonObject();
            if(!r.get("component").getAsString().equals(component))continue;
            var at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(r.get("address").getAsString(),16));
            byte[] desired=HexFormat.of().parseHex(r.get("bytes").getAsString());
            if(source.compareTo(at)<0 || source.compareTo(at.add(desired.length-1))>0)continue;
            for(JsonElement change:plan.getAsJsonArray("changes"))
                if(change.getAsJsonObject().get("name").getAsString().equals(entry.getKey()))return true;
            // Unchanged callers have no change record: check their entire live
            // range against the planned compiled bytes before accepting them.
            byte[] actual=new byte[desired.length];
            return p.getMemory().getBytes(at,actual)==actual.length && Arrays.equals(actual,desired);
        }
        return false;
    }
    @Override public void run() throws Exception {
        Path root=BAG2CE.root(this);
        if(!state.getProject().getName().equals("BAG2CE_Studio"))
            throw new IllegalStateException("Open BAG2CE_Studio first.");
        Path work=root.resolve("BAG2_build/generated/c_source");
        Files.createDirectories(work);
        Path snapshot=work.resolve("live-edits.json");
        Files.writeString(snapshot,BAG2CE.JSON.toJson(BAG2CE.export(state.getProject(),root,this,monitor,false)));
        JsonObject manifest=BAG2CE.manifest(root);
        ProcessBuilder pb=new ProcessBuilder(manifest.get("python").getAsString(),
            root.resolve("tools/ce_c.py").toString(),"compile","--edits",snapshot.toString());
        pb.directory(root.toFile()).redirectErrorStream(true);
        pb.environment().put("PYTHONIOENCODING","utf-8");
        Process process=pb.start();
        try(var reader=process.inputReader(java.nio.charset.StandardCharsets.UTF_8)) {
            String line;while((line=reader.readLine())!=null)println(line);
        }
        if(process.waitFor()!=0)throw new IllegalStateException("C compilation/import planning failed. No C bytes imported.");
        JsonObject plan=JsonParser.parseString(Files.readString(work.resolve("plan.json"))).getAsJsonObject();
        if(plan.get("schema").getAsInt()!=1 || !plan.get("profile").equals(manifest.get("profile")))
            throw new IllegalStateException("C plan profile/schema mismatch.");
        // Check that neither C inputs nor the live project changed during compilation.
        for(var input:plan.getAsJsonObject("inputs").entrySet()) {
            Path source=root.resolve(input.getKey()).normalize();
            if(!source.startsWith(root) || !BAG2CE.sha(Files.readAllBytes(source)).equals(input.getValue().getAsString()))
                throw new IllegalStateException("C inputs changed during compilation: "+source);
        }
        Map<String,Program> programs=new LinkedHashMap<>();
        Map<Program,Integer> transactions=new LinkedHashMap<>();
        boolean success=false;
        try {
            // Bindings are read-only preconditions too. Verify the live code/data
            // used to resolve absolute symbols before writing any program.
            if(plan.getAsJsonObject("functions").has("bindings"))
                for(var e:plan.getAsJsonObject("functions").getAsJsonObject("bindings").entrySet()) {
                    JsonObject b=e.getValue().getAsJsonObject();String name=b.get("component").getAsString();
                    if(!programs.containsKey(name))programs.put(name,
                        BAG2CE.program(state.getProject(),BAG2CE.component(manifest,name),this,monitor));
                    Program p=programs.get(name);
                    var at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(b.get("address").getAsString(),16));
                    byte[] expected=HexFormat.of().parseHex(b.get("bytes").getAsString()), actual=new byte[expected.length];
                    if(p.getMemory().getBytes(at,actual)!=actual.length || !Arrays.equals(actual,expected))
                        throw new IllegalStateException("Live symbol binding changed: "+e.getKey());
                }
            for(JsonElement e:plan.getAsJsonArray("changes")) {
                JsonObject c=e.getAsJsonObject();String name=c.get("component").getAsString();
                if(!name.equals("Character Select") && !name.equals("Select Extension") && !name.equals("Title and Options") && !name.equals("Game Flow") && !name.equals("Frida - Stage") && !name.equals("Main Executable") && !name.equals("CE Select Assets and Hooks"))
                    throw new IllegalStateException("Unmapped C target "+name);
                if(!programs.containsKey(name))programs.put(name,
                    BAG2CE.program(state.getProject(),BAG2CE.component(manifest,name),this,monitor));
            }
            for(Program p:programs.values())transactions.put(p,p.startTransaction("Compile character-select C"));
            for(JsonElement e:plan.getAsJsonArray("changes")) {
                JsonObject c=e.getAsJsonObject();Program p=programs.get(c.get("component").getAsString());
                var at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(c.get("address").getAsString(),16));
                byte[] old=HexFormat.of().parseHex(c.get("old").getAsString());
                byte[] next=HexFormat.of().parseHex(c.get("new").getAsString());
                byte[] actual=new byte[old.length];
                if(old.length==0 || old.length!=next.length || p.getMemory().getBytes(at,actual)!=old.length || !Arrays.equals(actual,old))
                    throw new IllegalStateException("Live Ghidra conflict: "+c.get("name"));
                if(plan.getAsJsonObject("functions").getAsJsonObject("regions").has(c.get("name").getAsString())
                    && !c.get("name").getAsString().equals("C_FunctionCode")) {
                    for(int i=1;i<old.length;i++)for(var ref:p.getReferenceManager().getReferencesTo(at.add(i)))
                        if((ref.getFromAddress().compareTo(at)<0 || ref.getFromAddress().compareTo(at.add(old.length-1))>0)
                            && !guardedCompiledCaller(p,plan,c.get("component").getAsString(),ref.getFromAddress()))
                            throw new IllegalStateException("Reference into replaced entry: "+ref);
                }
            }
            // All preconditions passed before writing any program. Preserve analysis.
            for(JsonElement e:plan.getAsJsonArray("changes")) {
                JsonObject c=e.getAsJsonObject();Program p=programs.get(c.get("component").getAsString());
                var at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(c.get("address").getAsString(),16));
                byte[] next=HexFormat.of().parseHex(c.get("new").getAsString());
                boolean code=plan.getAsJsonObject("functions").getAsJsonObject("regions").has(c.get("name").getAsString());
                // Pointer_ regions are data (a function pointer table entry): clear, never disassemble.
                boolean pointer=c.get("name").getAsString().startsWith("Pointer_");
                // Explicit hash-pinned allocation migration restores the old
                // texture bytes; clear our obsolete instructions as data.
                boolean retired=c.get("name").getAsString().startsWith("Retired_");
                if(code||retired)p.getListing().clearCodeUnits(at,at.add(next.length-1),false);
                p.getMemory().setBytes(at,next);
                if(code&&!pointer)new FlatProgramAPI(p,monitor).disassemble(at);
                println("Imported "+c.get("name").getAsString()+" at "+at);
            }
            success=true;
        } finally {
            for(var entry:transactions.entrySet())entry.getKey().endTransaction(entry.getValue(),success);
            try {
                // Non-active programs may have no GUI consumer. Releasing the
                // last consumer discards unsaved imports before export reopens
                // the program, despite the successful import log/receipt.
                if(success)for(Program p:programs.values())
                    if(p.isChanged() && p.getCurrentTransactionInfo()==null)
                        p.save("Save compiled CE tables and functions before export",monitor);
            } finally {
                for(Program p:programs.values())p.release(this);
            }
        }
        BAG2CE.export(state.getProject(),root,this,monitor);
        Path temporary=work.resolve("applied.json.tmp");
        Files.writeString(temporary,BAG2CE.JSON.toJson(plan)+"\n");
        Files.move(temporary,work.resolve("applied.json"),StandardCopyOption.REPLACE_EXISTING,StandardCopyOption.ATOMIC_MOVE);
        println("C tables and MIPS functions synced and exported. Existing Ghidra edits and analysis preserved.");
        String[] args=getScriptArgs();
        if(args.length>1 && args[1].equals("build"))BAG2CE.build(this,root);
    }
}
