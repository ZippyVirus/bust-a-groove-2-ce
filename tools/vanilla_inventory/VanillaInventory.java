// Offline inventory of untouched vanilla modules in a disposable project.
// Does not open or modify BAG2CE_Studio. No decompiler output is created.
import ghidra.app.script.GhidraScript;
import ghidra.program.database.ProgramDB;
import ghidra.program.flatapi.FlatProgramAPI;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import java.io.*;
import java.util.*;
import com.google.gson.*;

public class VanillaInventory extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        JsonArray modules = JsonParser.parseString(Files.readString(Paths.get(args[0]))).getAsJsonArray();
        Path out = Paths.get(args[1]); Files.createDirectories(out);
        Language lang = getLanguage(new LanguageID("MIPS:LE:32:default"));
        for (JsonElement element : modules) {
            monitor.checkCancelled();
            JsonObject spec = element.getAsJsonObject();
            String id = spec.get("id").getAsString();
            Path target = out.resolve(id + ".json");
            if (Files.exists(target)) {
                JsonObject cached = JsonParser.parseString(Files.readString(target)).getAsJsonObject();
                if (cached.has("analysis_key") && spec.has("analysis_key") &&
                        cached.get("analysis_key").equals(spec.get("analysis_key"))) {
                    println("INVENTORY cached " + id); continue;
                }
            }
            byte[] bytes = Files.readAllBytes(Paths.get(spec.get("binary").getAsString()));
            Program p = new ProgramDB(id, lang, lang.getDefaultCompilerSpec(), this);
            int tx = p.startTransaction("Disposable vanilla inventory");
            try {
                long base = Long.parseLong(spec.get("base").getAsString(), 16);
                AddressSpace space = p.getAddressFactory().getDefaultAddressSpace();
                Address start = space.getAddress(base);
                p.setImageBase(start, true);
                var block = p.getMemory().createInitializedBlock("vanilla", start,
                    new ByteArrayInputStream(bytes), bytes.length, monitor, false);
                block.setRead(true); block.setWrite(true); block.setExecute(true);
                FlatProgramAPI api = new FlatProgramAPI(p, monitor);
                TreeSet<Long> seeds = new TreeSet<>();
                // Strong MIPS-I non-leaf entry heuristic: addiu sp,sp,-frame.
                for (int off = 0; off + 4 <= bytes.length; off += 4) {
                    int w = (bytes[off]&255)|((bytes[off+1]&255)<<8)|((bytes[off+2]&255)<<16)|((bytes[off+3]&255)<<24);
                    if ((w & 0xffff0000) == 0x27bd0000 && (short)w < 0 && ((short)w & 7) == 0)
                        seeds.add(base + off);
                }
                for (JsonElement seed : spec.getAsJsonArray("seeds")) {
                    long a = Long.parseLong(seed.getAsString(),16);
                    if (a >= base && a < base + bytes.length) seeds.add(a);
                }
                for (long a : seeds) {
                    Address at = space.getAddress(a);
                    if (p.getListing().getInstructionContaining(at) == null) api.disassemble(at);
                    if (p.getListing().getInstructionAt(at) != null && p.getFunctionManager().getFunctionContaining(at) == null)
                        api.createFunction(at, null);
                }
                analyzeAll(p);
                // Follow concrete intra-module call destinations missed during initial creation.
                TreeSet<Address> calls = new TreeSet<>();
                for (Instruction ins : p.getListing().getInstructions(true)) {
                    if (ins.getFlowType().isCall())
                        for (Address dest : ins.getFlows())
                            if (p.getMemory().contains(dest)) calls.add(dest);
                }
                for (Address at : calls) {
                    if (p.getListing().getInstructionContaining(at) == null) api.disassemble(at);
                    if (p.getListing().getInstructionAt(at) != null && p.getFunctionManager().getFunctionContaining(at) == null)
                        api.createFunction(at, null);
                }
                analyzeAll(p);
                JsonObject result = new JsonObject();
                result.addProperty("id", id); result.addProperty("seeds", seeds.size());
                result.add("analysis_key", spec.get("analysis_key"));
                JsonArray funcs = new JsonArray(); AddressSet all = new AddressSet();
                for (Function f : p.getFunctionManager().getFunctions(true)) {
                    JsonObject item = new JsonObject();
                    item.addProperty("entry", f.getEntryPoint().toString());
                    item.addProperty("name", f.getName());
                    AddressSet code = new AddressSet();
                    for (Instruction ins : p.getListing().getInstructions(f.getBody(), true))
                        code.add(ins.getMinAddress(), ins.getMaxAddress());
                    item.addProperty("instruction_bytes", code.getNumAddresses());
                    JsonArray ranges = new JsonArray();
                    for (AddressRange range : code) {
                        JsonArray pair = new JsonArray(); pair.add(range.getMinAddress().getOffset());
                        pair.add(range.getMaxAddress().getOffset()+1); ranges.add(pair);
                    }
                    item.add("ranges", ranges); funcs.add(item); all.add(code);
                }
                result.add("functions", funcs);
                result.addProperty("function_instruction_bytes", all.getNumAddresses());
                long decoded = 0;
                for (Instruction ins : p.getListing().getInstructions(true)) decoded += ins.getLength();
                result.addProperty("all_instruction_bytes", decoded);
                Files.writeString(target, new GsonBuilder().setPrettyPrinting().create().toJson(result));
                println("INVENTORY " + id + " functions=" + funcs.size() + " code=" + all.getNumAddresses());
            } finally { p.endTransaction(tx, false); p.release(this); }
        }
    }
}
