// Disposable BAG1 USA flat-image research dump (floor/environment study, 2026-11-27). Run headless on an image from
// build_images.py imported raw at 80010000; never on a shared project program.
//   args: OUTFILE ITEM...   ITEM = hex address (decompile the function there, plus its callers' addresses)
//                                | range:LO-HI (decompile every seeded function whose entry lies in [LO, HI))
//@category BAG2 CE.Research
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class BAG1FloorDump extends GhidraScript {
    TreeSet<Long> seeds = new TreeSet<>();

    void seed(long lo, long hi) throws Exception {
        for (long pc = lo; pc + 4 <= hi; pc += 4) {
            int w = getInt(toAddr(pc));
            if ((w >>> 26) == 3) {
                long t = 0x80000000L | ((w & 0x3ffffffL) << 2);
                if (t >= 0x80010000L && t < 0x80200000L) seeds.add(t);
            }
        }
    }

    Function fn(long a) throws Exception {
        Function f = getFunctionAt(toAddr(a));
        if (f == null) { disassemble(toAddr(a)); f = createFunction(toAddr(a), null); }
        return f;
    }

    public void run() throws Exception {
        String[] args = getScriptArgs();
        long end = currentProgram.getMaxAddress().getOffset();
        seed(0x80010000L, Math.min(end, 0x80060000L));
        seed(0x801E17B0L, end);
        // overlay prologues (addiu sp,sp,-n) start functions too
        for (long pc = 0x801E17B0L; pc + 4 <= end; pc += 4) {
            int w = getInt(toAddr(pc));
            if ((w & 0xffff0000) == 0x27bd0000 && (short) w < 0) seeds.add(pc);
        }
        for (int i = 1; i < args.length; i++)
            if (!args[i].startsWith("range:")) seeds.add(Long.parseLong(args[i], 16));
        for (long s : seeds) { try { fn(s); } catch (Exception e) { } }
        PrintWriter out = new PrintWriter(args[0]);
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        try {
            List<Long> want = new ArrayList<>();
            for (int i = 1; i < args.length; i++) {
                if (args[i].startsWith("range:")) {
                    String[] p = args[i].substring(6).split("-");
                    long lo = Long.parseLong(p[0], 16), hi = Long.parseLong(p[1], 16);
                    for (long s : seeds) if (s >= lo && s < hi) want.add(s);
                } else want.add(Long.parseLong(args[i], 16));
            }
            for (long a : want) {
                Function f = getFunctionContaining(toAddr(a));
                if (f == null) f = fn(a);
                if (f == null) { out.println("NO FUNCTION " + Long.toHexString(a)); continue; }
                out.println("==== FUNCTION " + f.getEntryPoint() + " .. " + f.getBody().getMaxAddress());
                StringBuilder callers = new StringBuilder();
                for (Reference r : getReferencesTo(f.getEntryPoint())) callers.append(" ").append(r.getFromAddress());
                out.println("// callers:" + callers);
                DecompileResults r = d.decompileFunction(f, 60, monitor);
                if (r.decompileCompleted()) out.println(r.getDecompiledFunction().getC());
                else out.println("// decompile failed: " + r.getErrorMessage());
            }
        } finally { d.dispose(); out.close(); }
    }
}
