// Name the reviewed Frida camera entries without replacing existing programs.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
public class BAG2CE_FridaCameraAnnotations extends GhidraScript {
 public void run() throws Exception {
  if (!state.getProject().getName().equals("BAG2CE_Studio") ||
      !currentProgram.getName().equals("Frida - Stage")) throw new IllegalStateException("Select Studio Frida - Stage");
  long[] addresses={0x801DEA48L,0x801DE9DCL,0x801DF000L,0x801DF800L,0x801DB6D8L,0x801DCDCCL};
  String[] names={"FridaCamera_Update_Entry","FridaCamera_Angle_Entry","FridaCamera_Update","FridaCamera_Angle","Bag1Camera_Decode","Bag1Camera_Direct"};
  for(int i=0;i<addresses.length;i++){
   var a=toAddr(addresses[i]); disassemble(a);
   var f=getFunctionAt(a); if(f==null)f=createFunction(a,names[i]);
   else if(f.getSymbol().getSource()!=SourceType.USER_DEFINED)f.setName(names[i],SourceType.USER_DEFINED);
   setPreComment(a,"Reviewed Frida camera. Editable C: decomp/frida_stage/readable/camera.c. Build Edited C imports guarded bytes; original BAG1 decoder/director stay relocated machine code.");
  }
 }
}
