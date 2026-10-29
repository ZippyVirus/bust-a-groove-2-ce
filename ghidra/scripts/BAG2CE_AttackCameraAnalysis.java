// Refresh existing stage wrapper analysis and resident tail calls; no byte changes.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.FlowOverride;

public class BAG2CE_AttackCameraAnalysis extends GhidraScript {
    public void run() throws Exception {
        if (currentProgram.getName().equals("Frida - Stage")) {
            // This is an ordinary C tail call to a resident function in a
            // separate program, not a branch into missing overlay bytes.
            currentProgram.getListing().getInstructionAt(toAddr(0x801DF270L))
                .setFlowOverride(FlowOverride.CALL_RETURN);
            println("Marked resident matrix tail-call in the existing Frida wrapper");
            return;
        }
        if (!currentProgram.getName().equals("Hamm - Stage"))
            throw new IllegalStateException("Select the existing Hamm - Stage program");
        var start=toAddr(0x801DB7B8L);var end=toAddr(0x801DB803L);
        var f=currentProgram.getFunctionManager().getFunctionAt(start);
        if(f==null)throw new IllegalStateException("Existing pre-hook function missing");
        int tx=currentProgram.startTransaction("Attack camera pre-hook analysis");
        boolean ok=false;
        try {
            currentProgram.getListing().clearCodeUnits(start,end,false);
            var body=new AddressSet(start,end);
            new DisassembleCommand(start,body,true).applyTo(currentProgram,monitor);
            f.setBody(body);
            currentProgram.getListing().getInstructionAt(toAddr(0x801DB7F0L))
                .setFlowOverride(FlowOverride.CALL_RETURN);
            f.setComment("Shared framing/countdown, then preserve native BAG2 camera while " +
                "8005E525 owner is nonzero (1=P1,2=P2,3=both). Native attack target/easing " +
                "already ran before this final callback. Tail-call Camera_BuildMatrix " +
                "80017A50 during attacks, otherwise existing Hamm director 801DF528.");
            ok=true;
        } finally {currentProgram.endTransaction(tx,ok);}
        println("Refreshed existing 76-byte pre-hook body; no byte edits");
    }
}
