// Assign a source-sheet sprite to a select position by its reading-order number.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Edit Icon Sprite
import ghidra.app.script.GhidraScript;
public class BAG2CE_IconSprite extends GhidraScript {
    @Override public void run() throws Exception {
        var root=BAG2CE.root(this);
        var c=BAG2CE.component(BAG2CE.manifest(root),"Select Extension");
        var p=BAG2CE.program(state.getProject(),c,this,monitor);
        try {
            String[] args=getScriptArgs();
            int position=args.length>1?Integer.parseInt(args[1]):askInt("Select Icon","Position 1-24, counted left-to-right from the upper left:");
            int sprite=args.length>2?Integer.parseInt(args[2]):askInt("Select Icon","Sprite 1-28, counted DOWN seven rows in each source-sheet column:");
            if(position<1 || position>24 || sprite<1 || sprite>28)
                throw new IllegalArgumentException("Position must be 1-24 and sprite must be 1-28.");
            int seen=0,object=-1;
            var space=p.getAddressFactory().getDefaultAddressSpace();
            for(int i=0;i<28;i++) {
                int id=p.getMemory().getShort(space.getAddress(0x800A2800L+i*2))&65535;
                if(id>=1 && id<=24 && ++seen==position) {object=id-1;break;}
            }
            if(object<0)throw new IllegalStateException("Position missing from the Ghidra grid table. No bytes changed.");
            var at=space.getAddress(0x800A2840L+object*4);
            byte[] uv={(byte)(((sprite-1)/7)*44),(byte)(((sprite-1)%7)*28),44,28};
            int tx=p.startTransaction("Select position "+position+" uses sprite "+sprite);
            boolean success=false;
            try {p.getMemory().setBytes(at,uv);success=true;}
            finally {p.endTransaction(tx,success);}
            if(isRunningHeadless())p.save("Assign icon sprite",monitor);
            else {openProgram(p);goTo(at);}
            println("Position "+position+" now uses sprite "+sprite+" in Ghidra (object "+object+"). Build Candidate to update the disc.");
        } finally {p.release(this);}
    }
}
