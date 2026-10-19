// Export Ghidra edits and build the CE candidate. Does not boot or publish.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Build Candidate
import ghidra.app.script.GhidraScript;
public class BAG2CE_BuildCandidate extends GhidraScript {
    @Override public void run() throws Exception {
        BAG2CE.enableLauncher(this);
        var root=BAG2CE.root(this);
        BAG2CE.export(state.getProject(),root,this,monitor);
        BAG2CE.build(this,root);
    }
}
