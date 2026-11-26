// Build the private retail Game Flow program (NEW CE tool, 2026-11-26), run by tools/game_flow_ghidra.py.
// Args: names.tsv exe_text.bin exe_base_hex report.json
// The program was imported with BinaryLoader from the untouched entry-4 body at 8008F6C0. This script adds the
// untouched executable text at its load address and uninitialized RAM around both, creates every routine at its
// retail entry with the split's name, labels data and resident symbols, puts the annotation text in plate comments,
// analyzes, decompiles each routine and writes a report.
// @category BAG2CE

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;

import java.io.ByteArrayInputStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.List;

public class GameFlowRetailProgram extends GhidraScript {

    private void uninit(String name, long lo, long hi) throws Exception {
        if (hi > lo) {
            currentProgram.getMemory().createUninitializedBlock(name, toAddr(lo), hi - lo, false);
        }
    }

    private static String json(String s) {
        return "\"" + s.replace("\\", "\\\\").replace("\"", "\\\"") + "\"";
    }

    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        List<String> rows = Files.readAllLines(Paths.get(a[0]), StandardCharsets.UTF_8);
        byte[] exe = Files.readAllBytes(Paths.get(a[1]));
        long exeBase = Long.parseLong(a[2], 16);
        Memory mem = currentProgram.getMemory();
        MemoryBlock overlay = mem.getBlocks()[0];
        overlay.setName("game_flow");
        overlay.setWrite(true);
        overlay.setExecute(true);
        long ovLo = overlay.getStart().getOffset(), ovHi = overlay.getEnd().getOffset() + 1;
        long exeHi = exeBase + exe.length;
        MemoryBlock text = mem.createInitializedBlock("exe", toAddr(exeBase), new ByteArrayInputStream(exe),
                exe.length, monitor, false);
        text.setWrite(true);
        text.setExecute(true);
        uninit("ram_low", 0x80000000L, exeBase);
        uninit("exe_bss", exeHi, ovLo);
        uninit("ram_high", ovHi, 0x80200000L);
        mem.createUninitializedBlock("scratchpad", toAddr(0x1F800000L), 0x400, false);

        int funcs = 0, labels = 0, comments = 0;
        List<String> problems = new ArrayList<>();
        List<Address> routines = new ArrayList<>();
        for (String row : rows) {
            if (row.isEmpty() || row.startsWith("#")) continue;
            String[] f = row.split("\t", -1);       // kind, address, name, comment
            Address at = toAddr(Long.parseLong(f[1], 16));
            String name = f[2];
            if (f[0].equals("func")) {
                if (getInstructionAt(at) == null) disassemble(at);
                Function fn = getFunctionAt(at);
                if (fn == null) fn = createFunction(at, name);
                if (fn == null) { problems.add("no function at " + f[1] + " " + name); continue; }
                fn.setName(name, SourceType.USER_DEFINED);
                funcs++;
                if (at.getOffset() >= ovLo && at.getOffset() < ovHi) routines.add(at);
            } else {
                Symbol s = getSymbolAt(at);
                if (s == null || !s.getName().equals(name)) {
                    createLabel(at, name, true, SourceType.USER_DEFINED);
                }
                labels++;
            }
            if (f.length > 3 && !f[3].isEmpty()) {
                currentProgram.getListing().setComment(at, CodeUnit.PLATE_COMMENT, f[3].replace("\\n", "\n"));
                comments++;
            }
        }
        analyzeAll(currentProgram);

        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        int ok = 0;
        StringBuilder failed = new StringBuilder();
        for (Address at : routines) {
            Function fn = getFunctionAt(at);
            DecompileResults r = fn == null ? null : dec.decompileFunction(fn, 60, monitor);
            if (r != null && r.decompileCompleted()) ok++;
            else failed.append(failed.length() == 0 ? "" : ",").append(json(at.toString()));
        }
        dec.dispose();
        StringBuilder out = new StringBuilder("{\n");
        out.append(" \"overlay\": [").append(json(Long.toHexString(ovLo))).append(", ")
           .append(json(Long.toHexString(ovHi))).append("],\n");
        out.append(" \"functions_named\": ").append(funcs).append(",\n");
        out.append(" \"labels\": ").append(labels).append(",\n");
        out.append(" \"plate_comments\": ").append(comments).append(",\n");
        out.append(" \"overlay_routines\": ").append(routines.size()).append(",\n");
        out.append(" \"decompiled\": ").append(ok).append(",\n");
        out.append(" \"decompile_failed\": [").append(failed).append("],\n");
        out.append(" \"problems\": [");
        for (int i = 0; i < problems.size(); i++) out.append(i == 0 ? "" : ",").append(json(problems.get(i)));
        out.append("]\n}\n");
        Files.write(Paths.get(a[3]), out.toString().getBytes(StandardCharsets.UTF_8));
        println("report " + a[3]);
    }
}
