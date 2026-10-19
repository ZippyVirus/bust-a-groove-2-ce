// Change the permanent select-grid Y position in all three initialization callers.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Edit Icon Grid Position
import ghidra.app.script.GhidraScript;
import ghidra.program.flatapi.FlatProgramAPI;
public class BAG2CE_GridPosition extends GhidraScript {
    @Override public void run() throws Exception {
        var root=BAG2CE.root(this);
        var c=BAG2CE.component(BAG2CE.manifest(root),"Character Select");
        var p=BAG2CE.program(state.getProject(),c,this,monitor);
        try {
            int y=getScriptArgs().length>1?Integer.parseInt(getScriptArgs()[1]):askInt("Character Select","Grid Y in game pixels (current "+(p.getMemory().getShort(p.getAddressFactory().getDefaultAddressSpace().getAddress(0x8008F95CL))&65535)+"). Larger values move down.");
            if(y<0 || y>239)throw new IllegalArgumentException("Y must be between 0 and 239.");
            long[] setters={0x8008F88CL,0x8008F8D4L,0x8008F95CL};
            for(long at:setters) if((p.getMemory().getInt(p.getAddressFactory().getDefaultAddressSpace().getAddress(at))&0xFFFF0000)!=0x24060000)
                throw new IllegalStateException("Unexpected grid setter instruction; no changes applied.");
            boolean center=getScriptArgs().length>2 && getScriptArgs()[2].equals("center");
            var origin=p.getAddressFactory().getDefaultAddressSpace().getAddress(0x80092620L);
            if(center && (p.getMemory().getInt(origin)&0xFFFF0000)!=0x24050000)
                throw new IllegalStateException("Unexpected icon X instruction; no changes applied.");
            int tx=p.startTransaction("Set icon grid Y = "+y);boolean success=false;
            try {
                FlatProgramAPI api=new FlatProgramAPI(p,monitor);
                for(long at:setters) {
                    var address=p.getAddressFactory().getDefaultAddressSpace().getAddress(at);
                    api.clearListing(address,address.add(3));
                    p.getMemory().setInt(address,0x24060000|y);api.disassemble(address);
                }
                if(center) {
                    api.clearListing(origin,origin.add(3));
                    p.getMemory().setInt(origin,0x2405FFA4);api.disassemble(origin);
                }
                success=true;
            } finally {p.endTransaction(tx,success);}
            if(isRunningHeadless())p.save("Set icon grid position",monitor);
            else {
                openProgram(p);
                goTo(p.getAddressFactory().getDefaultAddressSpace().getAddress(0x8008F95CL));
            }
            println("Grid Y set to "+y+" in Ghidra. Run BAG2CE_BuildCandidate to export and rebuild; this has not changed the disc yet.");
        } finally {p.release(this);}
    }
}
