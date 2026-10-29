// Restore the live hype byte's data annotation after withdrawing the task's overlap.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
public class BAG2CE_HammHypeAnnotation extends GhidraScript {
    public void run() throws Exception {
        if(!currentProgram.getName().equals("Hamm - Stage"))throw new IllegalStateException("Select Hamm stage");
        var a=toAddr(0x801DB8B8L);
        if(getByte(a)!=0)throw new IllegalStateException("Hype initial byte must be zero");
        if(getDataAt(a)==null)createByte(a);
        createLabel(a,"HammStage_Hype",false);
        setEOLComment(a,"LIVE mutable hype state: draw wrapper801DB708 stores0/1/2; stage reads801E224C,801E3034. Never allocate code across this byte.");
        println("Restored hype data annotation; no byte changes");
    }
}
