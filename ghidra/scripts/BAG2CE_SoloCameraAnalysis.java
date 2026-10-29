// Name and annotate the guarded shared camera-floor output in existing Studio.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.FlowOverride;
public class BAG2CE_SoloCameraAnalysis extends GhidraScript {
    public void run() throws Exception {
        if(currentProgram.getName().equals("Frida - Stage")) {
            currentProgram.getListing().getInstructionAt(toAddr(0x801DF884L))
                .setFlowOverride(FlowOverride.CALL_RETURN);
            println("Marked resident LookAt tail-call in Frida pose output");
            return;
        }
        if (!currentProgram.getName().equals("Hamm - Stage"))
            throw new IllegalStateException("Select existing Hamm - Stage");
        var start=toAddr(0x801DB804L);var f=getFunctionAt(start);
        if(f==null)f=createFunction(start,"Bag1Stage_CameraAngle");
        f.setBody(new AddressSet(start,toAddr(0x801DB88FL)));
        currentProgram.getListing().getInstructionAt(toAddr(0x801DB888L))
            .setFlowOverride(FlowOverride.CALL_RETURN);
        f.setComment("Shared bag1_camera_pose.h copies private eye/target/roll, " +
            "raises only rendered eye Y to at least128 above floor0, then calls " +
            "resident Camera_LookAt80017998. Native attacks/results bypass this " +
            "ordinary BAG1 path. The raw spline is unchanged. Confirmed path15 " +
            "went below ground on both stages; notes/solo_camera_20261026/HANDOFF.md.");
        println("Annotated existing mapped camera-floor helper; no byte changes");
    }
}
