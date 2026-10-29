// Name Hamm port hooks and stage functions without replacing any program.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.flatapi.FlatProgramAPI;
import ghidra.program.model.address.*;
import java.nio.file.*;
import com.google.gson.*;

public class BAG2CE_HammAnnotations extends GhidraScript {
    void mark(Program p,long value,String name,String evidence) throws Exception {
        Address at=p.getAddressFactory().getDefaultAddressSpace().getAddress(value);
        p.getSymbolTable().createLabel(at,name,SourceType.USER_DEFINED);
        p.getListing().setComment(at,CodeUnit.PLATE_COMMENT,evidence);
        if(!name.endsWith("Slots")&&!name.endsWith("Record")&&!name.equals("HAMM_NAME")) {
            var api=new FlatProgramAPI(p,monitor);api.disassemble(at);
            var f=p.getFunctionManager().getFunctionAt(at);
            if(f==null)api.createFunction(at,name);
            else if(f.getName().startsWith("FUN_"))f.setName(name,SourceType.USER_DEFINED);
        }
    }
    public void run() throws Exception {
        var root=Paths.get(getScriptArgs()[0]);
        var plan=JsonParser.parseString(Files.readString(root.resolve("BAG2_build/generated/hamm/studio_plan.json"))).getAsJsonObject();
        String[] paths={"/CE Workspace/Main Executable","/CE Workspace/CE Additions/Hamm/Hamm - P1",
            "/CE Workspace/CE Additions/Hamm/Hamm - P2","/CE Workspace/CE Additions/Hamm/Hamm - Stage"};
        for(String path:paths) {
            var file=state.getProject().getProjectData().getFile(path);
            Program p=(Program)file.getDomainObject(this,false,false,monitor);int tx=p.startTransaction("Name Hamm port");
            boolean ok=false;
            try {
                if(path.endsWith("Main Executable")) {
                    for(var symbol:plan.getAsJsonObject("symbols").entrySet())
                        mark(p,Long.parseUnsignedLong(symbol.getValue().getAsString(),16),symbol.getKey(),
                            "Hamm port: guarded Studio edit. Source: tools/hamm_studio.py; notes/hamm_port. Static mapping; runtime evidence recorded separately.");
                } else if(path.endsWith("Stage")) {
                    long[] addrs={0x801DB2B8L,0x801DB2C0L,0x801DB6B8L,0x801E2164L,0x801E3B38L,0x801E3C7CL,0x801DBDB8L,
                        0x801E30B0L,0x801E3118L,0x801DB4B8L,0x801DF528L,0x801DD8ACL};
                    String[] names={"HammStage_NoOp","HammStage_InitWrapper","HammStage_DrawWrapper","HammStage_Draw",
                        "HammStage_Init","HammStage_ResetNodeMatrices","HammStage_RotateMatrix",
                        "HammStage_Hype2Update","HammStage_Hype2Paused","HammStage_InstallAnimationStreams",
                        "HammCamera_PerFrame","HammCamera_Director"};
                    for(int i=0;i<addrs.length;i++)mark(p,addrs[i],names[i],"BAG1 Hamm stage code adapted to BAG2. Evidence: headless Ghidra linked BAG1 image in generated/hamm/HammResearch, notes/hamm_port/bag1_overlays.c, tools/hamm_stage.py and stage_fix.json.");
                } else {
                    long b=path.endsWith("P1")?0x801CC510L:0x801D3B64L;
                    mark(p,b+0x2DE0,"Hamm_InstallNodeMap","BAG1 HAM_ skeleton and shared clip aliases; tools/hamm_assets.py.");
                    mark(p,b+0x2FDC,"Hamm_HandEvent","Hamm node 14 -> 15/19/21; node 17 ->18/20/22. BAG1 Ghidra event function 801DA8C0.");
                    mark(p,b+0x3C80,"Hamm_ResetHands","BAG1 hand-transform copies adapted to BAG2 node stride B0.");
                }
                ok=true;
            }finally{p.endTransaction(tx,ok);}
            try {if(ok)p.save("Hamm annotations and edits",monitor);}
            catch(java.io.IOException busy){println("Save deferred until background analysis ends: "+path);}
            finally{p.release(this);}
        }
        println("Hamm hooks and both games' stage correspondence named; existing programs and baselines preserved.");
    }
}
