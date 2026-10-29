// @category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.data.ArrayDataType;
import ghidra.program.model.data.ByteDataType;
public class BAG2CE_CampaignIcons extends GhidraScript {
 public void run() throws Exception {
  if(!currentProgram.getName().equals("Main Executable"))throw new IllegalStateException("Main Executable required");
  var fm=currentProgram.getFunctionManager();
  var table=new AddressSet(toAddr("80048410"),toAddr("8004845F"));
  var code=new AddressSet(toAddr("80048560"),toAddr("800485EB"));
  for(var range:new AddressSet[]{table,code}) {
   var owners=fm.getFunctionsOverlapping(range);
   while(owners.hasNext()) {
    var f=owners.next();
    if(f.getEntryPoint().compareTo(range.getMinAddress())<0) {
     var body=new AddressSet(f.getBody());body.delete(range);f.setBody(body);
    }
   }
  }
  clearListing(toAddr("80048410"),toAddr("8004845F"));
  createData(toAddr("80048410"),new ArrayDataType(ByteDataType.dataType,80,1));
  createLabel(toAddr("80048410"),"CE_CampaignMapRects",true,SourceType.USER_DEFINED);
  String[][] rows={{"CE_CampaignMapIconBridge","8002D9DC","8002DA07"},
   {"CE_CampaignMapIcon","80048560","8004859F"},
   {"CE_CampaignMapUpload","800485A0","800485CB"}};
  for(var row:rows) {
   var a=toAddr(row[1]);var b=toAddr(row[2]);
   clearListing(a,b);disassemble(a);
   var f=fm.getFunctionAt(a);
   if(f==null)f=fm.createFunction(row[0],a,new AddressSet(a,b),SourceType.USER_DEFINED);
   else {f.setName(row[0],SourceType.USER_DEFINED);f.setBody(new AddressSet(a,b));}
   setPlateComment(a,"Compiled C campaign icon fix: decomp/main_executable/readable/campaign_icons.c and campaign_icon_bridge.c. Route 20 uses hamburger record 19. See notes/hamm_vs_icon_20261028/HANDOFF.md.");
  }
  println("Named campaign icon C and complete map table; existing analysis preserved; no bytes changed.");
 }
}
