// Read-only BAG1 project inventory and targeted Hamm reverse engineering.
//@category BAG2 CE.Research
import ghidra.app.script.GhidraScript;
import ghidra.framework.model.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class BAG1_HammResearch extends GhidraScript {
    PrintWriter out;
    void visit(DomainFolder folder) throws Exception {
        for (DomainFile file : folder.getFiles()) {
            out.println("PROGRAM " + file.getPathname());
            if (!file.getContentType().equals("Program")) continue;
            Program p = (Program)file.getDomainObject(this, false, false, monitor);
            try {
                out.println("RANGE " + p.getMinAddress() + " " + p.getMaxAddress());
                if (file.getName().toLowerCase().contains("ham")) {
                    DecompInterface d = new DecompInterface(); d.openProgram(p);
                    for (Function f : p.getFunctionManager().getFunctions(true)) {
                        out.println("FUNCTION " + f.getEntryPoint() + " " + f.getName());
                        var r=d.decompileFunction(f,30,monitor);
                        if(r.decompileCompleted())out.println(r.getDecompiledFunction().getC());
                    }
                    d.dispose();
                }
            } finally {p.release(this);}
        }
        for (DomainFolder child : folder.getFolders()) visit(child);
    }
    public void run() throws Exception {
        out = new PrintWriter(getScriptArgs()[0]);
        try {visit(state.getProject().getProjectData().getRootFolder());}
        finally {out.close();}
    }
}
