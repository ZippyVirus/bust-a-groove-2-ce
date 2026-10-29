// Name/comment the reviewed port-presentation helpers in the existing workspace.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
public class BAG2CE_PortedPresentationAnnotations extends GhidraScript {
 public void run() throws Exception {
  if(!state.getProject().getName().equals("BAG2CE_Studio"))throw new IllegalStateException("Use Studio");
  long[] addresses;
  String[] names;
  String note;
  if(currentProgram.getName().equals("Main Executable")){
   addresses=new long[]{0x800483ACL,0x8001525CL,0x8001467CL};
   names=new String[]{"CE_VsPresentationMode","Camera_StartResultShot","Camera_PlayPath"};
   note="Confirmed from current instructions and native runtime. VS helper substitutes text-only presentation for packed id 0 costumes 2..5 only; it never changes the real game type. Result camera chooses slots 24..26, requests -1024 speed (quarter path frame), and waits via 8005E520. Ported result paths must be the native 60-frame paths. See docs/PORTING_BAG1.md and notes/port_regressions_20261024/.";
  }else if(currentProgram.getName().equals("Hamm - Stage")){
   addresses=new long[]{0x801DB2F8L,0x801DBBF8L,0x801DB7B8L};
   names=new String[]{"Bag1Stage_ApplyFraming","Bag1Stage_ReadyGoDraw","HammCamera_PresentationPreHook"};
   note="Compiled from the same bag1_presentation.h as Frida: native default actor scales 85 -> BAG1 132, anchors +/-520 -> +/-784; Ready/Go banners in zero-intro XA pre-roll. The pre-hook calls both then tail-jumps to the existing relocated Hamm director at 801DF528. Allocations are checked baseline-zero padding, below camera, stage animation and native stack reservations.";
  }else throw new IllegalStateException("Select Main Executable or Hamm - Stage");
  for(int i=0;i<addresses.length;i++){
   var a=toAddr(addresses[i]);disassemble(a);
   var f=getFunctionAt(a);
   if(f==null)f=createFunction(a,names[i]);
   else if(f.getSymbol().getSource()==SourceType.DEFAULT)f.setName(names[i],SourceType.USER_DEFINED);
   setPreComment(a,note);
  }
 }
}
