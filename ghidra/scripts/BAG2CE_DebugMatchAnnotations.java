// Label the enabled C debug-match functions in the existing Studio programs.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
public class BAG2CE_DebugMatchAnnotations extends GhidraScript {
 public void run() throws Exception {
  var root=BAG2CE.root(this); var manifest=BAG2CE.manifest(root);
  String[] components={"Main Executable","Main Executable","Game Flow","Select Extension","Character Select"};
  long[] addresses={0x8002D8D8L,0x8002ED4CL,0x80096A94L,0x800A1900L,0x80090B50L};
  String[] names={"CE_DebugScene_LoadStep","CE_EndingViewerDispatch","GameFlow_FinishMatch","SelectState_ExitFade_C","SelectState_ExitFade"};
  for(int i=0;i<addresses.length;i++){
   var p=BAG2CE.program(state.getProject(),BAG2CE.component(manifest,components[i]),this,monitor);
   int tx=p.startTransaction("Document single-stage debug match C");
   try{
    var api=new ghidra.program.flatapi.FlatProgramAPI(p,monitor);
    var a=p.getAddressFactory().getDefaultAddressSpace().getAddress(addresses[i]);
    api.disassemble(a);var f=p.getFunctionManager().getFunctionAt(a);
    if(f==null)f=api.createFunction(a,names[i]);
    else if(f.getSymbol().getSource()!=SourceType.USER_DEFINED || f.getName().equals("CE_DebugPractice_Finish")) f.setName(names[i],SourceType.USER_DEFINED);
    api.setPreComment(a,"Enabled C-to-Studio debug single-stage flow. Edit decomp/game_flow/c_build/debug_match.c or decomp/character_select/readable/character_select/select_flow.c. Mode 2=request picker, 3=one active debug battle, 1=ending viewer. VS presentation during native scene loading; human/CPU gameplay retained. Completion returns to Options without campaign progression.");
   }finally{p.endTransaction(tx,true);}
  }
 }
}
