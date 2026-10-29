// Remove only the unmodified flat copies created by the obsolete setup script.
//@category BAG2 CE.Research
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import com.google.gson.*;

public class BAG2CE_HammCleanup extends GhidraScript {
    public void run() throws Exception {
        if(!state.getProject().getName().equals("BAG2CE_Studio"))throw new Exception("Wrong project");
        var root=Paths.get(getScriptArgs()[0]);
        JsonObject m=JsonParser.parseString(Files.readString(root.resolve("BAG2_build/generated/ghidra/workspace.json"))).getAsJsonObject();
        var data=state.getProject().getProjectData();int count=0;
        for(var element:m.getAsJsonArray("components")) {
            var c=element.getAsJsonObject();String expected=c.get("project_path").getAsString();
            String flat="/CE Workspace/"+c.get("name").getAsString();
            if(flat.equals(expected)||data.getFile(expected)==null)continue;
            var file=data.getFile(flat);if(file==null)continue;
            if(file.isOpen())throw new Exception("Flat copy open: "+flat);
            Program p=(Program)file.getDomainObject(this,false,false,monitor);boolean matches;
            try {
                byte[] bytes=new byte[c.get("size").getAsInt()];
                p.getMemory().getBytes(p.getMinAddress(),bytes);
                matches=BAG2CE.sha(bytes).equals(c.get("baseline_sha256").getAsString());
                if(p.getFunctionManager().getFunctionCount()>0)throw new Exception("Unexpected analysis: "+flat);
            }finally{p.release(this);}
            if(!matches)throw new Exception("Flat copy differs, preserved: "+flat);
            file.delete();count++;
        }
        println("Removed "+count+" verified unmodified flat copies. Nested programs preserved.");
    }
}
