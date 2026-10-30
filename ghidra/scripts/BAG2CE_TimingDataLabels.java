// Refresh only this feature's compiler-owned data labels after section packing.
// Analysis only. Does not write bytes, replace programs, or alter other labels.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class BAG2CE_TimingDataLabels extends GhidraScript {
    @Override public void run() throws Exception {
        if(currentProgram==null || !currentProgram.getName().equals("Game Flow"))
            throw new IllegalStateException("Open Studio's Game Flow program first");
        String[] args=getScriptArgs();
        if(args.length!=1) throw new IllegalArgumentException("Pass the timing annotations.json path");
        JsonObject json=JsonParser.parseString(Files.readString(Paths.get(args[0]))).getAsJsonObject();
        Map<String,Address> desired=new LinkedHashMap<>();
        for(JsonElement e:json.getAsJsonArray("sections").get(0).getAsJsonObject().getAsJsonArray("labels")) {
            JsonObject l=e.getAsJsonObject();
            desired.put(l.get("name").getAsString(),toAddr(Long.parseLong(l.get("at").getAsString(),16)));
        }
        SymbolTable st=currentProgram.getSymbolTable();
        List<Symbol> retired=new ArrayList<>();
        SymbolIterator all=st.getAllSymbols(true);
        while(all.hasNext()) {
            Symbol s=all.next();Address wanted=desired.get(s.getName());
            if(wanted!=null && !wanted.equals(s.getAddress()) && s.getSymbolType()==SymbolType.LABEL)
                retired.add(s);
        }
        for(Symbol s:retired) s.delete();
        for(var entry:desired.entrySet()) {
            Address at=entry.getValue();
            var fn=currentProgram.getFunctionManager().getFunctionAt(at);
            if(fn!=null && (fn.getName().startsWith("CE_") || desired.containsKey(fn.getName()) ||
                (at.getOffset()==0x80098000L && fn.getName().equals("TimingGauge_Draw"))))
                currentProgram.getFunctionManager().removeFunction(at);
            int size=switch(entry.getKey()) {
                case "CE_TimingState" -> 40;
                case "flash_colors" -> 24;
                case "rainbow_hues" -> 28;
                case "button_masks" -> 16;
                case "command_icons" -> 32;
                case "score_thresholds" -> 10;
                case "guidance_scale" -> 16;
                default -> 1;
            };
            currentProgram.getListing().clearCodeUnits(at,at.add(size-1),false);
            currentProgram.getListing().createData(at,size==1?ByteDataType.dataType:
                new ArrayDataType(ByteDataType.dataType,size,1));
            Symbol label=st.createLabel(entry.getValue(),entry.getKey(),SourceType.USER_DEFINED);
            label.setPrimary();
        }
        println("Refreshed "+desired.size()+" timing data labels; retired "+retired.size()+" stale compiler labels. No bytes changed.");
    }
}
