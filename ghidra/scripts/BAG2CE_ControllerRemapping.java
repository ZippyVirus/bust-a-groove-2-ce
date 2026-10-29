// @category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.symbol.SourceType;
import java.util.ArrayList;
public class BAG2CE_ControllerRemapping extends GhidraScript {
 public void run() throws Exception {
  if(currentProgram==null || !currentProgram.getName().equals("CE Options Menus"))throw new IllegalStateException("Select CE Options Menus");
  var fm=currentProgram.getFunctionManager();
  var remove=new ArrayList<ghidra.program.model.address.Address>();
  for(var f:fm.getFunctions(true)) if(f.getEntryPoint().getOffset()>=0x800A2000L && f.getEntryPoint().getOffset()<0x800A37E0L)remove.add(f.getEntryPoint());
  for(var a:remove)fm.removeFunction(a);
  // Exact function extents from the MIPS ELF symbol table, 2026-10-28 revision.
  String[][] rows={new String[]{"CE_Remap_stored","800A2000","800A204F"},
new String[]{"CE_Remap_block","800A2050","800A206F"},
new String[]{"CE_Remap_sound","800A2070","800A207F"},
new String[]{"CE_Remap_selector_arrow","800A2080","800A2103"},
new String[]{"CE_Remap_dot","800A2104","800A2197"},
new String[]{"CE_Remap_text","800A2198","800A21DF"},
new String[]{"CE_Remap_shown","800A21E0","800A225B"},
new String[]{"CE_Remap_value","800A225C","800A2337"},
new String[]{"CE_RemapPopup","800A2B60","800A2C23"},
new String[]{"CE_RemapUpdate","800A2338","800A2B5F"},
new String[]{"CE_RemapDispatch","800A2C24","800A314B"}};
  for(var row:rows){var a=toAddr(row[1]);var b=toAddr(row[2]);clearListing(a,b);disassemble(a);fm.createFunction(row[0],a,new AddressSet(a,b),SourceType.USER_DEFINED);setPlateComment(a,"Compiled C: tools/options_menus/remapping.c; guarded Studio allocation. See decomp/controller_remapping/README.md.");}
  println("Named compiled C remapping routines; no bytes changed.");
 }
}
