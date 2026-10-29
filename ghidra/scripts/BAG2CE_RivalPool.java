// @category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.symbol.SourceType;
public class BAG2CE_RivalPool extends GhidraScript {
 public void run() throws Exception {
  String[][] rows;
  switch(currentProgram.getName()) {
   case "Character Select": rows=new String[][]{
    {"CE_Grid_LinkFor","800945BC","800945F7"},
    {"CE_Profile_AllocSprite","800945F8","80094637"},
    {"CE_Rivals_Seed","800946CC","80094717"},
    {"CE_Pool_Store","800925B8","8009266B"},
    {"CE_Rivals_ExcludeClones","80094638","800946CB"}};break;
   case "Select Extension": rows=new String[][]{
    {"CE_Pool_SaveBase","800A23A0","800A23AB"},
    {"CE_Pool_Load","800A22FC","800A239F"},
    {"CE_Rivals_Refill","800A1D28","800A1F43"},
    {"CE_Pool_SelectUpdate","800A1ACC","800A1D27"}};break;
   case "CE Options Menus": rows=new String[][]{
    {"CE_RivalsFrame","800A0A00","800A0A47"},
    {"CE_RivalsText","800A0A48","800A0AEB"},
    {"CE_RivalsCursor","800A0AEC","800A0B47"}};break;
   default: throw new IllegalStateException("Select a Rivals component");
  }
  var fm=currentProgram.getFunctionManager();
  if(currentProgram.getName().equals("CE Options Menus")) {
   var obsolete=fm.getFunctionAt(toAddr("800A0A98"));
   if(obsolete!=null) {
    if(!obsolete.getName().equals("FUN_800a0a98"))throw new IllegalStateException("Independent function at old cursor entry");
    fm.removeFunction(obsolete.getEntryPoint());
   }
  }
  if(currentProgram.getName().equals("Select Extension")) {
   var obsolete=fm.getFunctionAt(toAddr("800A1D9C"));
   if(obsolete!=null) {
    if(!obsolete.getName().equals("CE_Rivals_Refill"))throw new IllegalStateException("Independent function at old refill entry");
    fm.removeFunction(obsolete.getEntryPoint());
   }
  }
  // Remove only obsolete entries created by this annotation pass.
  String[] obsoleteAddresses=currentProgram.getName().equals("Character Select")?
    new String[]{"800925F4","800945FC","80094690"}:new String[]{};
  for(var hex:obsoleteAddresses) {
   var f=fm.getFunctionAt(toAddr(hex));
   if(f!=null) {
    if(!(f.getName().startsWith("CE_Pool_") || f.getName().startsWith("CE_Rivals_")))throw new IllegalStateException("Independent obsolete entry "+hex);
    fm.removeFunction(f.getEntryPoint());
   }
  }
  for(var row:rows) {
   var a=toAddr(row[1]);var b=toAddr(row[2]);var range=new AddressSet(a,b);
   var owners=fm.getFunctionsOverlapping(range);
   while(owners.hasNext()) {
    var owner=owners.next();
    if(!owner.getEntryPoint().equals(a)) {
     var body=new AddressSet(owner.getBody());body.delete(range);owner.setBody(body);
    }
   }
   clearListing(a,b);disassemble(a);
   var f=fm.getFunctionAt(a);
   if(f==null) f=fm.createFunction(row[0],a,range,SourceType.USER_DEFINED);
   else {f.setName(row[0],SourceType.USER_DEFINED);f.setBody(range);}
   setPlateComment(a,"Compiled C for Rivals: select_pool.c / tools/options_menus/rivals_menu.c. Exact ELF extent; no byte changes. See notes/rivals_roster_20261028/HANDOFF.md.");
  }
  println("Named compiled Rivals routines without changing bytes.");
 }
}
