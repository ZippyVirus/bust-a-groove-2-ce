// Import the reviewed native-label relocation, checking every old byte first.
//@category BAG2 CE.Assets
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.data.*;
import ghidra.program.flatapi.FlatProgramAPI;
import java.nio.file.*;
import java.util.*;
import com.google.gson.*;

public class BAG2CE_NativeLabel extends GhidraScript {
    public void run() throws Exception {
        if(!state.getProject().getName().equals("BAG2CE_Studio"))throw new Exception("Wrong project");
        Path root=Paths.get(getScriptArgs()[0]);
        JsonObject plan=JsonParser.parseString(Files.readString(root.resolve("notes/lettering_native_20261025/studio_plan.json"))).getAsJsonObject().getAsJsonObject("components");
        JsonArray manifest=JsonParser.parseString(Files.readString(root.resolve("BAG2_build/generated/ghidra/workspace.json"))).getAsJsonObject().getAsJsonArray("components");
        Map<String,Program> programs=new LinkedHashMap<>();
        try {
            for(var c:manifest) {
                var component=c.getAsJsonObject();String name=component.get("name").getAsString();
                if(!plan.has(name))continue;
                var file=state.getProject().getProjectData().getFile(component.get("project_path").getAsString());
                Program p=(Program)file.getDomainObject(this,false,false,monitor);programs.put(name,p);
                for(var v:plan.getAsJsonArray(name)) {
                    var q=v.getAsJsonObject();var a=p.getAddressFactory().getAddress(q.get("address").getAsString());
                    byte[] old=HexFormat.of().parseHex(q.get("old").getAsString()), next=HexFormat.of().parseHex(q.get("new").getAsString()), actual=new byte[old.length];
                    if(old.length!=next.length || p.getMemory().getBytes(a,actual)!=old.length || (!Arrays.equals(old,actual) && !Arrays.equals(next,actual)))throw new Exception("Expected bytes differ: "+name+" "+a);
                }
            }
            if(programs.size()!=plan.size())throw new Exception("Missing component");
            for(var entry:programs.entrySet()) {
                Program p=entry.getValue();int tx=p.startTransaction("Native-resolution Burger Dog label");boolean ok=false;
                try {
                    FlatProgramAPI api=new FlatProgramAPI(p,monitor);
                    for(var v:plan.getAsJsonArray(entry.getKey())) {
                        var q=v.getAsJsonObject();var a=p.getAddressFactory().getAddress(q.get("address").getAsString());
                        byte[] next=HexFormat.of().parseHex(q.get("new").getAsString());
                        // Clear obsolete instructions before replacing their allocation with TIM data.
                        api.clearListing(a,a.add(next.length-1));p.getMemory().setBytes(a,next);
                        if(q.get("disassemble").getAsBoolean())api.disassemble(a);
                    }
                    if(entry.getKey().equals("CE Select Assets and Hooks")) {
                        for(long old:new long[]{0x800ba000L,0x800ba100L})p.getFunctionManager().removeFunction(api.toAddr(old));
                        for(var row:new Object[][]{{0x800a8a00L,"CE_BurgerDog_SetupNativeLabel"},{0x800a8b00L,"CE_BurgerDog_UseHamm"}}) {
                            api.createFunction(api.toAddr((Long)row[0]),(String)row[1]);
                        }
                        api.createData(api.toAddr(0x800b9dc0L),new ArrayDataType(ByteDataType.dataType,4340,1));
                        api.createLabel(api.toAddr(0x800b9dc0L),"BurgerDog_NativeName_TIM",true,SourceType.USER_DEFINED);
                    }
                    ok=true;
                } finally {p.endTransaction(tx,ok);}
                // The script framework owns an outer transaction on its active
                // program. The caller saves that program after this job returns.
                if(p.getCurrentTransactionInfo()==null)p.save("Save guarded native lettering edits",monitor);
                println("Updated "+entry.getKey());
            }
        } finally {for(Program p:programs.values())p.release(this);}
    }
}
