// Name PsyQ SDK library functions from tools/psyq_sigmatch.py's symbol CSV.
// Names only: never changes program bytes. Applies to currentProgram.
// Args: <psyq_symbols.csv> [report.txt]
//   For each Confirmed/Likely row whose "check" (CRC-32 of the first 8 bytes)
//   still equals the program's bytes (CE code may have replaced dead library functions):
//     - a function with a default name (FUN_...) is renamed to the SDK name;
//     - a function with a project name keeps it, the SDK name becomes a
//       secondary label, and the row is reported;
//     - no function: a label is added (no function is created).
//   A plate comment records library, module and match level.
//   Rows whose bytes no longer match are skipped and reported.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.*;
import java.nio.file.*;
import java.util.*;

public class BAG2CE_ApplyPsyqSymbols extends GhidraScript {
    @Override public void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 1) throw new IllegalArgumentException("Args: <psyq_symbols.csv> [report.txt]");
        List<String> lines = Files.readAllLines(Paths.get(a[0]));
        List<String> log = new ArrayList<>();
        Program p = currentProgram;
        Memory mem = p.getMemory();
        SymbolTable st = p.getSymbolTable();
        int renamed = 0, kept = 0, labelled = 0, skipped = 0;
        int tx = p.startTransaction("BAG2CE PsyQ symbols");
        boolean done = false;
        try {
            for (String line : lines.subList(1, lines.size())) {
                String[] c = line.split(",", -1);
                if (c.length < 8) continue;
                String conf = c[5];
                if (!conf.equals("Confirmed") && !conf.equals("Likely")) continue;
                Address x = p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.decode(c[0]));
                String name = c[1];
                String chk = c[7];
                byte[] head = new byte[8];
                mem.getBytes(x, head);
                java.util.zip.CRC32 crc = new java.util.zip.CRC32();
                crc.update(head);
                String have = String.format("%08X", crc.getValue());
                if (!have.equalsIgnoreCase(chk)) {
                    log.add("SKIP " + c[0] + " " + name + ": bytes changed (crc " + have + " != " + chk + ")");
                    skipped++;
                    continue;
                }
                String plate = "PsyQ " + name + " (" + (c[2].isEmpty() ? "SDK" : c[2] + " " + c[3])
                    + "), " + conf + " by " + c[4] + " match; tools/psyq_sigmatch.py";
                Function fn = p.getFunctionManager().getFunctionAt(x);
                if (fn != null) {
                    boolean isDefault = fn.getSymbol().getSource() == SourceType.DEFAULT
                        || fn.getName().startsWith("FUN_");
                    if (isDefault) {
                        fn.setName(name, SourceType.IMPORTED);
                        renamed++;
                    } else if (!fn.getName().equals(name)) {
                        st.createLabel(x, name, SourceType.IMPORTED);
                        log.add("KEEP " + c[0] + " " + fn.getName() + " (SDK name " + name + " added as label)");
                        kept++;
                    }
                } else {
                    st.createLabel(x, name, SourceType.IMPORTED);
                    labelled++;
                }
                CodeUnit cu = p.getListing().getCodeUnitAt(x);
                if (cu != null) {
                    String old = cu.getComment(CodeUnit.PLATE_COMMENT);
                    if (old == null || !old.contains("tools/psyq_sigmatch.py"))
                        cu.setComment(CodeUnit.PLATE_COMMENT, old == null ? plate : old + "\n" + plate);
                }
            }
            done = true;
        } finally { p.endTransaction(tx, done); }
        log.add(0, String.format("%s: renamed %d, kept project name %d, labels %d, skipped %d",
            p.getName(), renamed, kept, labelled, skipped));
        for (String s : log) println(s);
        if (a.length > 1) Files.write(Paths.get(a[1]), log);
    }
}
