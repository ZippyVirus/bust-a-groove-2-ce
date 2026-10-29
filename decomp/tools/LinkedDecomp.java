// Export tool for decomp/<component> (run by decomp/tools/export_decomp.py, never by
// hand against BAG2CE_Studio). Runs in a throwaway headless project whose program is
// a linked memory image of several components, so cross-component jumps (CE thunks,
// detours) are followed inline. Writes one decompiled file per entry plus _index.csv.
// Args, image setup:  <blocksFile>            lines "name hexbase path"; the first
//                                               block is the imported program itself
// Args, export:       <blocksFile> <entriesFile> <outDir> <banner>
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class LinkedDecomp extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        List<String> blocks = Files.readAllLines(Paths.get(a[0]));
        for (int i = 1; i < blocks.size(); i++) {
            String[] p = blocks.get(i).split(" ", 3);
            if (p.length < 3) continue;
            Address base = toAddr(Long.parseLong(p[1], 16));
            if (currentProgram.getMemory().getBlock(base) != null) continue;
            File f = new File(p[2]);
            try (InputStream in = new FileInputStream(f)) {
                MemoryBlock b = currentProgram.getMemory().createInitializedBlock(p[0], base, in, f.length(), monitor, false);
                b.setRead(true); b.setWrite(true); b.setExecute(true);
            }
        }
        if (a.length == 2 && a[1].equals("analyze")) {
            // Full auto-analysis of the linked image (needed to recover switch jump
            // tables). Functions and names from annotations are applied afterwards.
            analyzeAll(currentProgram);
            return;
        }
        if (a.length == 1) return;   // image only; annotations are applied by another script
        List<Address> entries = new ArrayList<>();
        for (String line : Files.readAllLines(Paths.get(a[1]))) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            Address e = toAddr(Long.parseLong(line.split("\\s+")[0], 16));
            entries.add(e);
            if (getInstructionAt(e) == null) new DisassembleCommand(e, null, true).applyTo(currentProgram, monitor);
        }
        for (Address e : entries)
            if (getFunctionAt(e) == null) new CreateFunctionCmd(e).applyTo(currentProgram, monitor);
        // The entry list is authoritative for the primary block: functions that auto-
        // analysis added there are reported (they may be real) and removed, then the
        // listed functions' bodies are recomputed.
        File outDir = new File(a[2]); outDir.mkdirs();
        MemoryBlock primary = currentProgram.getMemory().getBlocks()[0];
        for (MemoryBlock mb : currentProgram.getMemory().getBlocks())
            if (mb.getStart().getOffset() == Long.parseLong(blocks.get(0).split(" ", 3)[1], 16)) primary = mb;
        StringBuilder extra = new StringBuilder();
        Set<Address> keep = new HashSet<>(entries);
        List<Function> drop = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true))
            if (primary.contains(f.getEntryPoint()) && !keep.contains(f.getEntryPoint())) drop.add(f);
        if (entries.stream().anyMatch(primary::contains)) {
            for (Function f : drop) {
                extra.append(f.getEntryPoint()).append(',').append(f.getName()).append('\n');
                currentProgram.getFunctionManager().removeFunction(f.getEntryPoint());
            }
            for (Address e : entries) {
                Function f = getFunctionAt(e);
                if (f != null) CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
            }
            Files.writeString(new File(outDir, "_analysis_extra_functions.csv").toPath(), "entry,name\n" + extra);
        }
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        File out = new File(a[2]); out.mkdirs();
        StringBuilder idx = new StringBuilder("entry,name,body\n");
        for (Address e : entries) {
            Function f = getFunctionAt(e);
            if (f == null) { idx.append(e + ",NOFUNC,\n"); continue; }
            DecompileResults r = d.decompileFunction(f, 300, monitor);
            String code = r.decompileCompleted() ? r.getDecompiledFunction().getC()
                : ("/* DECOMPILE FAILED: " + r.getErrorMessage() + " */\n");
            StringBuilder ranges = new StringBuilder();
            for (AddressRange ar : f.getBody()) ranges.append(ar.getMinAddress() + "-" + ar.getMaxAddress() + " ");
            Files.writeString(new File(out, e.toString().toUpperCase() + "_" + f.getName() + ".c").toPath(),
                "/* GENERATED by decomp/tools/export_decomp.py (" + a[3] + "). Do not edit.\n"
                + " * Raw Ghidra decompiler output, not compilable source.\n"
                + " * " + f.getName() + " @ " + e + "\n * body: " + ranges.toString().trim() + " */\n" + code);
            idx.append(e + "," + f.getName() + "," + ranges.toString().trim() + "\n");
        }
        Files.writeString(new File(out, "_index.csv").toPath(), idx.toString());
    }
}
