// Analyze a disposable linked BAG1 image, never an existing project program.
//@category BAG2 CE.Research
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class HammOverlayResearch extends GhidraScript {
    public void run() throws Exception {
        TreeSet<Long> entries = new TreeSet<>();
        for(long[] range:new long[][]{{0x801da778L,0x801dbec4L},{0x801e17b0L,0x801e3b50L}}) {
            entries.add(range[0]);
            for(long pc=range[0];pc+4<range[1];pc+=4) {
                int w=getInt(toAddr(pc));
                if((w>>>26)==3)entries.add(0x80000000L|((w&0x3ffffffL)<<2));
                if((w&0xffff0000)==0x27bd0000 && (short)w<0)entries.add(pc);
            }
        }
        entries.add(0x801e2164L);entries.add(0x801e3b38L);
        entries.add(0x80015c44L);entries.add(0x80036610L);entries.add(0x8004bf7cL);
        PrintWriter out=new PrintWriter(getScriptArgs()[0]);
        DecompInterface d=new DecompInterface();d.openProgram(currentProgram);
        try {
            for(long addr:entries) {
                if(addr<0x801da778L && addr!=0x80015c44L && addr!=0x80036610L && addr!=0x8004bf7cL)continue;
                disassemble(toAddr(addr));
                var f=getFunctionAt(toAddr(addr));
                if(f==null)f=createFunction(toAddr(addr),null);
                if(f==null)continue;
                out.println("FUNCTION "+f.getEntryPoint()+" "+f.getName());
                var r=d.decompileFunction(f,30,monitor);
                if(r.decompileCompleted())out.println(r.getDecompiledFunction().getC());
            }
        }finally{d.dispose();out.close();}
    }
}
