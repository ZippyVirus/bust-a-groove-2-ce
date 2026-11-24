// Apply a decomp annotations.json (names, types, comments, functions, flow overrides).
// Analysis only: never changes program bytes or memory blocks.
// Args: <annotations.json> <studio|linked> [report.txt]
//   studio: open each section's project program and apply; then save each program
//           (File > Save or MCP save_project_program). Warns if a program already
//           had unsaved changes before this script ran. Re-running is idempotent.
//   linked: apply every section to currentProgram (scratch linked image), no flow
//           overrides, plus external names. Used by decomp/tools.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.framework.model.DomainFile;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.util.CodeUnitInsertionException;
import ghidra.program.model.data.DataUtilities.ClearDataMode;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class BAG2CE_ApplyAnnotations extends GhidraScript {
    CategoryPath CAT = new CategoryPath("/BAG2CE_Select");   // per file: "types_category"
    final List<String> log = new ArrayList<>();
    int ok = 0, skipped = 0;

    void note(String s) { log.add(s); println(s); }

    @Override public void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 2) throw new IllegalArgumentException("Args: <annotations.json> <studio|linked> [report]");
        Path json = Paths.get(a[0]);
        boolean linked = a[1].equals("linked");
        JsonObject root = JsonParser.parseString(Files.readString(json)).getAsJsonObject();
        // types_header is optional (decomp/endings has none): no header imports no types.
        String header = root.has("types_header")
            ? Files.readString(json.getParent().resolve(root.get("types_header").getAsString())) : "";
        // "includes": shared files (e.g. ../main_executable/annotations.json) whose
        // externals and globals are appended to this file's own.
        for (String key : new String[] {"externals", "globals"}) if (!root.has(key)) root.add(key, new JsonArray());
        if (root.has("includes")) for (JsonElement inc : root.getAsJsonArray("includes")) {
            JsonObject o = JsonParser.parseString(Files.readString(json.getParent().resolve(inc.getAsString()).normalize())).getAsJsonObject();
            for (String key : new String[] {"externals", "globals"})
                if (o.has(key)) root.getAsJsonArray(key).addAll(o.getAsJsonArray(key));
        }
        if (root.has("types_category")) CAT = new CategoryPath(root.get("types_category").getAsString());
        String primary = root.getAsJsonArray("sections").get(0).getAsJsonObject().get("component").getAsString();
        if (linked) {
            Program p = currentProgram;
            int tx = p.startTransaction("BAG2CE annotations (linked)");
            boolean done = false;
            try {
                importTypes(p, header);
                applyExternals(p, root.getAsJsonArray("externals"), false);
                for (JsonElement s : root.getAsJsonArray("sections")) applySection(p, s.getAsJsonObject(), true);
                applyGlobals(p, root.getAsJsonArray("globals"));
                done = true;
            } finally { p.endTransaction(tx, done); }
        } else {
            for (JsonElement e : root.getAsJsonArray("sections")) {
                JsonObject s = e.getAsJsonObject();
                DomainFile f = state.getProject().getProjectData().getFile(s.get("program").getAsString());
                if (f == null) { note("MISSING program " + s.get("program")); continue; }
                Program p = (Program) f.getDomainObject(this, true, false, monitor);
                try {
                    boolean dirty = p.isChanged();
                    int tx = p.startTransaction("BAG2CE annotations");
                    boolean done = false;
                    try {
                        importTypes(p, header);
                        applySection(p, s, false);
                        if (s.get("component").getAsString().equals(primary)) applyGlobals(p, root.getAsJsonArray("globals"));
                        done = true;
                    } finally { p.endTransaction(tx, done); }
                    // The GUI runs scripts inside a transaction on the active program, so saving
                    // here can fail; save afterwards (File > Save or MCP save_project_program).
                    note((dirty ? "WARNING: had unsaved changes before this script; " : "") + "applied, not yet saved: " + f.getPathname());
                } finally { p.release(this); }
            }
            // Main-executable routines the select code depends on: names only where the
            // function still has a default name; plate comments carry the evidence.
            DomainFile f = state.getProject().getProjectData().getFile("/CE Workspace/Main Executable");
            if (f != null && root.has("externals")) {
                Program p = (Program) f.getDomainObject(this, true, false, monitor);
                try {
                    boolean dirty = p.isChanged();
                    int tx = p.startTransaction("BAG2CE annotations (externals)");
                    boolean done = false;
                    try {
                        JsonArray exe = new JsonArray();
                        for (JsonElement e : root.getAsJsonArray("externals"))
                            if (e.getAsJsonObject().get("component").getAsString().equals("Main Executable")) exe.add(e);
                        applyExternals(p, exe, true);
                        done = true;
                    } finally { p.endTransaction(tx, done); }
                    note((dirty ? "WARNING: had unsaved changes before this script; " : "") + "applied, not yet saved: " + f.getPathname());
                } finally { p.release(this); }
            }
        }
        note("done: " + ok + " applied, " + skipped + " skipped");
        if (a.length > 2) Files.write(Paths.get(a[2]), log);
    }

    /**
     * Imports the restricted header (base typedefs, typedef struct, typedef enum, in
     * dependency order) into /BAG2CE_Select. Structures are built field by field
     * without implicit padding; the header spells every offset out explicitly.
     */
    void importTypes(Program p, String header) throws Exception {
        String src = header.replaceAll("(?s)/\\*.*?\\*/", " ").replaceAll("//[^\\n]*", " ").replaceAll("(?m)^\\s*#.*$", " ");
        DataTypeManager dtm = p.getDataTypeManager();
        java.util.regex.Matcher m = java.util.regex.Pattern.compile(
            "typedef\\s+(struct|enum)\\s+(\\w+)\\s*\\{(.*?)\\}\\s*(\\w+)\\s*;|typedef\\s+([\\w ]+?)\\s+(\\w+)\\s*;",
            java.util.regex.Pattern.DOTALL).matcher(src);
        int n = 0;
        while (m.find()) {
            DataType made;
            if (m.group(1) == null) {
                made = new TypedefDataType(CAT, m.group(6), cType(p, m.group(5)), dtm);
            } else if (m.group(1).equals("struct")) {
                StructureDataType s = new StructureDataType(CAT, m.group(4), 0, dtm);
                for (String field : m.group(3).split(";")) {
                    String f = field.trim().replace("*", " * ");
                    if (f.isEmpty()) continue;
                    int count = -1;
                    if (f.endsWith("]")) {
                        count = Integer.parseInt(f.substring(f.indexOf('[') + 1, f.length() - 1).trim());
                        f = f.substring(0, f.indexOf('[')).trim();
                    }
                    int cut = f.lastIndexOf(' ');
                    DataType dt = cType(p, f.substring(0, cut));
                    if (count > 0) dt = new ArrayDataType(dt, count, dt.getLength());
                    s.add(dt, dt.getLength(), f.substring(cut + 1), null);
                }
                made = s;
            } else {
                EnumDataType e = new EnumDataType(CAT, m.group(4), 4, dtm);
                for (String item : m.group(3).split(",")) {
                    String[] kv = item.trim().split("\\s*=\\s*");
                    if (kv.length == 2) e.add(kv[0], Long.decode(kv[1].trim()));
                }
                made = e;
            }
            dtm.addDataType(made, DataTypeConflictHandler.REPLACE_HANDLER);
            n++;
            ok++;
        }
        StringBuilder sizes = new StringBuilder();
        Category category = dtm.getCategory(CAT);
        if (category != null) for (DataType dt : category.getDataTypes())
            if (dt instanceof Structure) sizes.append(' ').append(dt.getName()).append('=').append(dt.getLength());
        note("imported " + n + " header types into " + CAT + "; sizes:" + sizes);
    }

    Address addr(Program p, String hex) { return p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(hex, 16)); }
    boolean mapped(Program p, Address x) { return p.getMemory().contains(x); }

    void appendComment(Program p, Address x, CommentType kind, String text) {
        Listing l = p.getListing();
        String old = l.getComment(kind, x);
        if (old != null && old.contains(text)) return;
        l.setComment(x, kind, old == null || old.isEmpty() ? text : old + "\n" + text);
    }

    /** Replace this script's earlier block (header line .. "Evidence:" line), keep everything else. */
    String merge(String old, String header, String text) {
        if (old == null || old.isEmpty()) return text;
        if (old.contains(text)) return old;
        List<String> kept = new ArrayList<>();
        boolean skipping = false;
        for (String line : old.split("\n", -1)) {
            if (!skipping && line.startsWith(header)) { skipping = true; continue; }
            if (skipping) { if (line.startsWith("Evidence:")) skipping = false; continue; }
            kept.add(line);
        }
        String rest = String.join("\n", kept).strip();
        return rest.isEmpty() ? text : rest + "\n" + text;
    }

    void applySection(Program p, JsonObject s, boolean linked) throws Exception {
        Listing listing = p.getListing();
        if (!linked && s.has("flow_overrides")) for (JsonElement e : s.getAsJsonArray("flow_overrides")) {
            JsonObject o = e.getAsJsonObject();
            Address x = addr(p, o.get("at").getAsString());
            Instruction ins = listing.getInstructionAt(x);
            if (ins == null) { note("no instruction for flow override at " + x); skipped++; continue; }
            ins.setFlowOverride(FlowOverride.valueOf(o.get("type").getAsString()));
            new DisassembleCommand(x.add(8), null, true).applyTo(p, monitor);
            appendComment(p, x, CommentType.PRE, o.get("comment").getAsString());
            ok++;
        }
        // Optional per-program analysis options (boolean), e.g. so a jump over a helper placed
        // inside a routine is not re-split into a tail call by Shared Return Calls.
        if (!linked && s.has("analysis_options")) for (var o : s.getAsJsonObject("analysis_options").entrySet()) {
            p.getOptions(Program.ANALYSIS_PROPERTIES).setBoolean(o.getKey(), o.getValue().getAsBoolean());
            note("analysis option " + o.getKey() + " = " + o.getValue());
        }
        // Optional: branch targets that analysis wrongly made functions. Only an auto-created
        // function or one with the listed label name is removed; the label stays.
        if (!linked && s.has("branch_targets")) for (JsonElement e : s.getAsJsonArray("branch_targets")) {
            JsonObject o = e.getAsJsonObject();
            Address x = addr(p, o.get("at").getAsString());
            Function fn = listing.getFunctionAt(x);
            if (fn == null) continue;
            boolean auto = fn.getSymbol().getSource() == SourceType.DEFAULT || fn.getName().startsWith("FUN_");
            if (!auto && !fn.getName().equals(o.get("name").getAsString())) {
                note("kept function " + fn.getName() + " at listed branch target " + x); skipped++; continue;
            }
            p.getFunctionManager().removeFunction(x);
            note("branch target, function removed: " + x);
            ok++;
        }
        List<Function> touched = new ArrayList<>();
        Set<Address> labelOnly = new HashSet<>();
        // Pass 1: create every missing entry first so bodies stop at neighbouring entries.
        for (JsonElement e : s.getAsJsonArray("functions")) {
            JsonObject f = e.getAsJsonObject();
            if (linked && f.has("studio_only")) continue;
            Address x = addr(p, f.get("entry").getAsString());
            if (!mapped(p, x)) continue;
            if (listing.getInstructionAt(x) == null) new DisassembleCommand(x, null, true).applyTo(p, monitor);
            if (listing.getFunctionAt(x) != null) continue;
            if (!linked && listing.getFunctionContaining(x) != null) { labelOnly.add(x); continue; }
            new CreateFunctionCmd(x).applyTo(p, monitor);
        }
        for (JsonElement e : s.getAsJsonArray("functions")) {
            JsonObject f = e.getAsJsonObject();
            if (linked && f.has("studio_only")) continue;
            Address x = addr(p, f.get("entry").getAsString());
            if (!mapped(p, x)) { note("unmapped function " + x); skipped++; continue; }
            String name = f.get("name").getAsString();
            String plate = f.has("comment") ? f.get("comment").getAsString() : "";
            plate = name + " [" + f.get("confidence").getAsString() + "] @" + f.get("entry").getAsString() + "\n" + plate
                + (f.has("evidence") ? "\nEvidence: " + f.get("evidence").getAsString() : "");
            Function fn = listing.getFunctionAt(x);
            if (labelOnly.contains(x)) {
                createLabel(p, x, name);
                listing.setComment(x, CommentType.PLATE, merge(listing.getComment(CommentType.PLATE, x), name + " [", plate));
                note("label only (inside " + listing.getFunctionContaining(x).getName() + "): " + name);
                ok++;
                continue;
            }
            if (fn == null) { note("could not create function " + name + " at " + x); skipped++; continue; }
            boolean keep = f.has("keep_name") && f.get("keep_name").getAsBoolean();
            boolean isDefault = fn.getSymbol().getSource() == SourceType.DEFAULT || fn.getName().startsWith("FUN_") || fn.getName().startsWith("thunk_FUN_");
            if (!fn.getName().equals(name)) {
                if (isDefault || !keep) {
                    if (!isDefault) note("renamed user function " + fn.getName() + " -> " + name);
                    try { fn.setName(name, SourceType.USER_DEFINED); }
                    catch (ghidra.util.exception.DuplicateNameException duplicate) {
                        boolean present = false;
                        for (Symbol alias : p.getSymbolTable().getSymbols(x))
                            if (alias.getName().equals(name)) present = true;
                        if (!present) throw duplicate;
                        note("kept existing alias " + name + " at " + x);
                    }
                } else note("kept existing name " + fn.getName() + " (annotation " + name + ")");
            }
            fn.setComment(merge(fn.getComment(), name + " [", plate));
            if (f.has("prototype")) {
                try {
                    FunctionDefinitionDataType sig = signature(p, f.get("prototype").getAsString());
                    if (!new ApplyFunctionSignatureCmd(x, sig, SourceType.USER_DEFINED).applyTo(p, monitor))
                        throw new IllegalStateException("signature command failed");
                } catch (Exception ex) { note("prototype not applied for " + name + ": " + ex.getMessage()); skipped++; }
            }
            touched.add(fn);
            ok++;
        }
        for (Function fn : touched) CreateFunctionCmd.fixupFunctionBody(p, fn, monitor);
        if (s.has("comments")) for (JsonElement e : s.getAsJsonArray("comments")) {
            JsonObject c = e.getAsJsonObject();
            Address x = addr(p, c.get("at").getAsString());
            if (!mapped(p, x)) { skipped++; continue; }
            appendComment(p, x, CommentType.PRE, c.get("text").getAsString());
            ok++;
        }
        if (s.has("labels")) for (JsonElement e : s.getAsJsonArray("labels")) applyLabel(p, e.getAsJsonObject());
    }

    void createLabel(Program p, Address x, String name) throws Exception {
        SymbolTable st = p.getSymbolTable();
        for (Symbol existing : st.getSymbols(x))
            if (existing.getName().equals(name)) return;
        Symbol prim = st.getPrimarySymbol(x);
        boolean userNamed = prim != null && prim.getSource() != SourceType.DEFAULT && prim.getSource() != SourceType.ANALYSIS && !prim.getName().equals(name)
            && !prim.getName().startsWith("DAT_") && !prim.getName().startsWith("PTR_") && !prim.getName().startsWith("FUN_");
        Symbol s = st.createLabel(x, name, SourceType.USER_DEFINED);
        if (!userNamed) s.setPrimary();
        else note("kept primary " + prim.getName() + " at " + x + "; added " + name);
    }

    /** "ret name(type a, type *b)" using C keywords and this header's types only. */
    FunctionDefinitionDataType signature(Program p, String proto) {
        int open = proto.indexOf('('), close = proto.lastIndexOf(')');
        String[] head = proto.substring(0, open).trim().split("\\s+");
        FunctionDefinitionDataType sig = new FunctionDefinitionDataType(head[head.length - 1], p.getDataTypeManager());
        sig.setReturnType(cType(p, String.join(" ", Arrays.copyOf(head, head.length - 1))));
        List<ParameterDefinition> params = new ArrayList<>();
        String inner = proto.substring(open + 1, close).trim();
        if (!inner.isEmpty() && !inner.equals("void")) {
            for (String part : inner.split(",")) {
                String t = part.trim().replace("*", " * ").trim();
                int cut = t.lastIndexOf(' ');
                params.add(new ParameterDefinitionImpl(t.substring(cut + 1), cType(p, t.substring(0, cut)), null));
            }
        }
        sig.setArguments(params.toArray(new ParameterDefinition[0]));
        return sig;
    }

    DataType cType(Program p, String spec) {
        String s = spec.trim();
        int stars = 0;
        while (s.endsWith("*")) { stars++; s = s.substring(0, s.length() - 1).trim(); }
        DataType dt = s.equals("void") ? VoidDataType.dataType : typeOf(p, s);
        if (dt == null) throw new IllegalArgumentException("unknown type " + s);
        for (int i = 0; i < stars; i++) dt = new PointerDataType(dt);
        return dt;
    }

    DataType typeOf(Program p, String spec) {
        String base = spec; int count = -1;
        int b = spec.indexOf('[');
        if (b > 0) { base = spec.substring(0, b); count = Integer.parseInt(spec.substring(b + 1, spec.indexOf(']'))); }
        DataType dt = switch (base.trim().replaceAll("\\s+", " ")) {
            case "char" -> CharDataType.dataType;
            case "signed char" -> SignedCharDataType.dataType;
            case "unsigned char" -> UnsignedCharDataType.dataType;
            case "short" -> ShortDataType.dataType;
            case "ushort", "unsigned short" -> UnsignedShortDataType.dataType;
            case "int" -> IntegerDataType.dataType;
            case "unsigned int" -> UnsignedIntegerDataType.dataType;
            case "pointer" -> PointerDataType.dataType;
            default -> null;
        };
        if (dt == null) {
            DataTypeManager dtm = p.getDataTypeManager();
            dt = dtm.getDataType(CAT, base);
            if (dt == null) {
                List<DataType> found = new ArrayList<>();
                dtm.findDataTypes(base, found);
                if (!found.isEmpty()) dt = found.get(0);
            }
        }
        if (dt == null) return null;
        return count < 0 ? dt : new ArrayDataType(dt, count, dt.getLength());
    }

    void applyLabel(Program p, JsonObject l) throws Exception {
        Address x = addr(p, l.get("at").getAsString());
        String name = l.get("name").getAsString();
        if (l.has("retired")) for (JsonElement r : l.getAsJsonArray("retired")) {
            for (Symbol s : p.getSymbolTable().getSymbols(x)) {
                if (s.getName().equals(r.getAsString())) { s.delete(); note("removed retired label " + r.getAsString()); }
            }
            String c = merge(p.getListing().getComment(CommentType.PLATE, x), r.getAsString() + " [", "\u0000");
            p.getListing().setComment(x, CommentType.PLATE, c.replace("\n\u0000", "").replace("\u0000", ""));
        }
        createLabel(p, x, name);
        if (mapped(p, x)) {
            String txt = name + " [" + l.get("confidence").getAsString() + "]: " + l.get("comment").getAsString()
                + (l.has("evidence") ? "\nEvidence: " + l.get("evidence").getAsString() : "");
            p.getListing().setComment(x, CommentType.PLATE, merge(p.getListing().getComment(CommentType.PLATE, x), name + " [", txt));
            String spec = l.has("type") ? l.get("type").getAsString() : "";
            boolean keep = l.has("keep_type") && l.get("keep_type").getAsBoolean();
            if (!spec.isEmpty() && !keep) {
                DataType dt = typeOf(p, spec);
                Address end = dt == null ? x : x.add(Math.max(dt.getLength(), 1) - 1);
                if (dt == null) { note("unknown type " + spec + " for " + name); skipped++; }
                else if (p.getListing().getInstructions(new ghidra.program.model.address.AddressSet(x, end), true).hasNext()) {
                    note("type not applied over instructions: " + name); skipped++;
                } else {
                    try { DataUtilities.createData(p, x, dt, -1, ClearDataMode.CLEAR_ALL_CONFLICT_DATA); }
                    catch (CodeUnitInsertionException ex) { note("type not applied for " + name + ": " + ex.getMessage()); skipped++; }
                }
            }
        }
        ok++;
    }

    void applyGlobals(Program p, JsonArray globals) throws Exception {
        for (JsonElement e : globals) {
            JsonObject g = e.getAsJsonObject();
            Address x = addr(p, g.get("address").getAsString());
            try {
                createLabel(p, x, g.get("name").getAsString());
                if (mapped(p, x)) appendComment(p, x, CommentType.PLATE, g.get("name").getAsString() + ": " + g.get("comment").getAsString());
                ok++;
            } catch (Exception ex) { note("global label not created " + g.get("name") + ": " + ex.getMessage()); skipped++; }
        }
    }

    void applyExternals(Program p, JsonArray ext, boolean studio) throws Exception {
        for (JsonElement e : ext) {
            JsonObject g = e.getAsJsonObject();
            Address x = addr(p, g.get("address").getAsString());
            String name = g.get("name").getAsString();
            if (!mapped(p, x)) { note("external unmapped " + name); skipped++; continue; }
            if (g.has("retired")) for (JsonElement r : g.getAsJsonArray("retired"))
                for (Symbol s : p.getSymbolTable().getSymbols(x))
                    if (s.getName().equals(r.getAsString()) && !s.isPrimary()) { s.delete(); note("removed retired label " + r.getAsString()); }
            Function fn = p.getListing().getFunctionAt(x);
            boolean labelOnly = g.has("label_only") && g.get("label_only").getAsBoolean();
            if (fn == null && !labelOnly && !(studio && p.getListing().getFunctionContaining(x) != null)) {
                if (p.getListing().getInstructionAt(x) == null) new DisassembleCommand(x, null, true).applyTo(p, monitor);
                new CreateFunctionCmd(x).applyTo(p, monitor);
                fn = p.getListing().getFunctionAt(x);
            }
            if (fn != null) {
                boolean isDefault = fn.getSymbol().getSource() == SourceType.DEFAULT || fn.getName().startsWith("FUN_");
                boolean replaces = false;
                if (g.has("replaces")) for (JsonElement r : g.getAsJsonArray("replaces"))
                    if (r.getAsString().equals(fn.getName())) replaces = true;
                if (!studio || isDefault || replaces || fn.getName().equals(name)) fn.setName(name, SourceType.USER_DEFINED);
                else note("kept existing name " + fn.getName() + " (annotation " + name + ")");
            } else createLabel(p, x, name);
            if (studio) {
                String txt = name + " [" + g.get("confidence").getAsString() + "] (select-screen dependency)\nEvidence: "
                    + g.get("evidence").getAsString();
                p.getListing().setComment(x, CommentType.PLATE, merge(p.getListing().getComment(CommentType.PLATE, x), name + " [", txt));
            }
            ok++;
        }
    }
}
