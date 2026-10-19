// Export byte changes from every CE workspace program, including open unsaved edits.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Export Edits
import ghidra.app.script.GhidraScript;
public class BAG2CE_ExportEdits extends GhidraScript {
    @Override public void run() throws Exception {
        BAG2CE.enableLauncher(this);
        var edits=BAG2CE.export(state.getProject(),BAG2CE.root(this),this,monitor);
        println("Exported changes in "+edits.getAsJsonArray("components").size()+" components to patches/ghidra/edits.json.");
    }
}
