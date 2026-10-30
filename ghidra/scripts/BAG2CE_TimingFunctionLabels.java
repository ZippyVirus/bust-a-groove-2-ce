// Refresh function boundaries only inside the compiler-owned timing HUD ranges.
// Preserves bytes, all data labels/comments, and every function outside those ranges.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;
public class BAG2CE_TimingFunctionLabels extends GhidraScript {
    public void run() throws Exception {
        if(currentProgram==null || !currentProgram.getName().equals("Game Flow"))
            throw new IllegalStateException("Target canonical Game Flow");
        JsonObject doc=JsonParser.parseString(Files.readString(Paths.get(getScriptArgs()[0]))).getAsJsonObject();
        long[][] ranges={{0x800946D8L,0x46c},{0x80094B44L,0x4c0},{0x800958F4L,0x69c},
            {0x80097DA0L,0x434},{0x800981D4L,0x43c},{0x80098610L,0x98},
            {0x80095520L,0x1e4},{0x80095704L,0x1f0}};
        String[] nativeNames={"Hud_ScoreColorForScore","Hud_DrawScore","Hud_DrawButtonPopup",
            "Hud_DrawCommandFrame","Hud_DrawCommandRow","Hud_AddResetDrawMode",
            "PolyGT4_DrawGradientRect","PolyGT4_DrawGradientRectMirrored"};
        var fm=currentProgram.getFunctionManager();
        List<Function> old=new ArrayList<>();
        var it=fm.getFunctions(true);
        while(it.hasNext()) {
            Function f=it.next();long a=f.getEntryPoint().getOffset();boolean owned=false;
            for(long[] r:ranges) if(a>=r[0] && a<r[0]+r[1]) owned=true;
            if(!owned) continue;
            String n=f.getName();
            if(!(n.startsWith("CE_") || n.startsWith("FUN_") || n.startsWith("thunk_") ||
                 n.equals("TimingGauge_Draw") || Arrays.asList(nativeNames).contains(n)))
                throw new IllegalStateException("Unowned function within compiler allocation: "+n+" at "+f.getEntryPoint());
            old.add(f);
        }
        for(Function f:old) fm.removeFunction(f.getEntryPoint());
        for(int i=0;i<ranges.length;i++) {
            Address a=toAddr(ranges[i][0]);
            fm.createFunction(nativeNames[i],a,new AddressSet(a,a.add(7)),SourceType.USER_DEFINED);
        }
        List<Function> fresh=new ArrayList<>();
        for(JsonElement e:doc.getAsJsonArray("sections").get(0).getAsJsonObject().getAsJsonArray("functions")) {
            JsonObject o=e.getAsJsonObject();Address a=toAddr(Long.parseLong(o.get("entry").getAsString(),16));
            Function f=fm.createFunction(o.get("name").getAsString(),a,new AddressSet(a,a.add(3)),SourceType.USER_DEFINED);
            fresh.add(f);
        }
        for(Function f:fresh) CreateFunctionCmd.fixupFunctionBody(currentProgram,f,monitor);
        println("Refreshed "+fresh.size()+" compiled functions and eight native ABI trampolines; no bytes changed.");
    }
}
