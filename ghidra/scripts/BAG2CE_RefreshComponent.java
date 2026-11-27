// Remove a stale copy of a SOURCE-OWNED CE component program so BAG2CE_Setup imports the current baseline.
// NEW CE (2026-11-25). Args: <project root> <component name>. Only components whose bytes are compiled from C and
// never edited in Ghidra are accepted (SOURCE_OWNED); every other program is left alone. A program whose stored
// baseline already matches the workspace manifest is kept. Names come back from the component's annotations.json
// (tools/game_flow_extension.py studio), so nothing hand-made is lost: put names and comments in the C.
//@category BAG2 CE
import java.io.IOException;
import java.nio.file.Path;
import java.util.Set;
import com.google.gson.*;
import ghidra.app.script.GhidraScript;
import ghidra.app.services.ProgramManager;
import ghidra.util.Swing;
import ghidra.framework.model.*;
import ghidra.program.model.listing.Program;

public class BAG2CE_RefreshComponent extends GhidraScript {
    private static final Set<String> SOURCE_OWNED = Set.of("Game Flow Extension");

    @Override public void run() throws Exception {
        if (!state.getProject().getName().equals("BAG2CE_Studio"))
            throw new IOException("Open the BAG2CE_Studio project.");
        String[] a = getScriptArgs();
        if (a.length < 2) throw new IllegalArgumentException("Args: <project root> <component name>");
        String name = a[1];
        if (!SOURCE_OWNED.contains(name))
            throw new IOException(name + " is not a source-owned component; refusing to remove it.");
        Path root = BAG2CE.root(this);
        JsonObject c = null;
        for (JsonElement e : BAG2CE.manifest(root).getAsJsonArray("components"))
            if (e.getAsJsonObject().get("name").getAsString().equals(name)) c = e.getAsJsonObject();
        if (c == null) throw new IOException(name + " is not in the workspace manifest.");
        DomainFile f = state.getProject().getProjectData().getFile(c.get("project_path").getAsString());
        if (f == null) { println(name + ": not imported yet"); return; }
        Program p = (Program) f.getDomainObject(this, false, false, monitor);
        String stored;
        try { stored = p.getOptions(Program.PROGRAM_INFO).getString("BAG2 CE baseline", ""); }
        finally { p.release(this); }
        if (stored.equals(c.get("baseline_sha256").getAsString())) { println(name + ": current, kept"); return; }
        // 2026-11-26: a copy open in this script's own CodeBrowser (left on the component's tab) is closed here first,
        // only when it has no unsaved changes; any other user of the file still refuses.
        ProgramManager pm = state.getTool() == null ? null : state.getTool().getService(ProgramManager.class);
        if (pm != null)
            for (Program open : pm.getAllOpenPrograms())
                if (open.getDomainFile().equals(f)) {
                    if (open.isChanged()) throw new IOException(name + " has unsaved changes in the CodeBrowser; save or close it.");
                    Swing.runNow(() -> pm.closeProgram(open, true));
                    println(name + ": closed in this CodeBrowser");
                }
        if (f.isCheckedOut() || f.isBusy()) throw new IOException(name + " is in use; close it first.");
        f.delete();
        println(name + ": stale baseline " + stored + " removed; BAG2CE_Setup imports the current one");
    }
}
