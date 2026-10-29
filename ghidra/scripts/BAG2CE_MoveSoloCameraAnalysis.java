// Remove only the misplaced helper function created by this task before moving it.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
public class BAG2CE_MoveSoloCameraAnalysis extends GhidraScript {
    public void run() throws Exception {
        if(!currentProgram.getName().equals("Hamm - Stage"))throw new IllegalStateException("Select Hamm stage");
        var f=getFunctionAt(toAddr(0x801DB840L));
        if(f==null || !f.getName().equals("Bag1Stage_CameraAngle"))throw new IllegalStateException("Task-owned helper missing");
        currentProgram.getFunctionManager().removeFunction(f.getEntryPoint());
        currentProgram.getListing().clearCodeUnits(toAddr(0x801DB804L),toAddr(0x801DB8CBL),false);
        println("Cleared task-owned helper analysis only; existing hype references preserved");
    }
}
