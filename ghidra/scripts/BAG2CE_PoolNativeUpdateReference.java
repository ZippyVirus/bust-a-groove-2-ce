// @category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.listing.FlowOverride;
public class BAG2CE_PoolNativeUpdateReference extends GhidraScript {
 public void run() throws Exception {
  if(!currentProgram.getName().equals("Select Extension"))throw new IllegalStateException("Select Extension required");
  String[] sites={"800A1C70","800A1CD4","800A1AE4"};int[] words={0x0C023E6C,0x08023E6C,0x0802A300};
  for(int i=0;i<sites.length;i++)if(getInt(toAddr(sites[i]))!=words[i])throw new IllegalStateException("Changed native update call site");
  var refs=currentProgram.getReferenceManager();
  for(int i=0;i<sites.length;i++) {
   var a=toAddr(sites[i]);
   var target=toAddr(i==2?"800A8C00":"8008F9B0");
   for(var ref:refs.getReferencesFrom(a))if(ref.getToAddress().equals(target))refs.delete(ref);
   var ref=refs.addExternalReference(a,i==2?"BAG2_SelectAssets":"BAG2_CharacterSelect",i==2?"CE_DebugSelect_Update":"Native_CharacterSelect_Update",target,SourceType.USER_DEFINED,0,RefType.UNCONDITIONAL_CALL);
   refs.setPrimary(ref,true);
   if(i!=0)getInstructionAt(a).setFlowOverride(FlowOverride.CALL_RETURN);
  }
  println("Resolved native and Debug update references to their known overlay functions; no bytes changed.");
 }
}
