// Guarded import of the reviewed 2026-11-02 Options style plan, preserving all other edits.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Program;
import ghidra.program.flatapi.FlatProgramAPI;
import ghidra.program.model.symbol.SourceType;
import com.google.gson.*;
import java.nio.file.*;
import java.nio.channels.*;
import java.util.*;

public class BAG2CE_ImportOptionsStyle extends GhidraScript {
 public void run() throws Exception {
  Path root=BAG2CE.root(this);
  // This checkout is the main checkout. The registry lock lives in its common .git.
  Path locks=root.resolve(".git/bag2ce-coordination");
  try(var channel=FileChannel.open(locks.resolve("ghidra.lock"),StandardOpenOption.CREATE,StandardOpenOption.WRITE);
      var lock=channel.tryLock(0,1,false)) {
   if(lock==null)throw new IllegalStateException("Studio is busy");
   println("Options style: acquired Studio lock");
   JsonObject plan=JsonParser.parseString(Files.readString(root.resolve("notes/widescreen_followup_20261102/import_plan.json"))).getAsJsonObject();
   for(var e:plan.getAsJsonObject("source_hashes").entrySet())
    if(!BAG2CE.sha(Files.readAllBytes(root.resolve(e.getKey()))).equals(e.getValue().getAsString()))
     throw new IllegalStateException("Source changed after review: "+e.getKey());
   var live=BAG2CE.export(state.getProject(),root,this,monitor,false);
   Files.writeString(root.resolve("notes/widescreen_followup_20261102/live_export.json"),BAG2CE.JSON.toJson(live));
   boolean already=live.equals(plan.getAsJsonObject("after"));
   if(!already && !live.equals(plan.getAsJsonObject("before")))
    throw new IllegalStateException("Live Studio differs from the reviewed export; reconcile before import");
   println("Options style: full live export matches review");
   var programs=new LinkedHashMap<String,Program>();
   var transactions=new LinkedHashMap<Program,Integer>(); boolean success=false;
   try {
    JsonObject manifest=BAG2CE.manifest(root);
    for(var e:plan.getAsJsonObject("changes").entrySet()) {
     Program p=BAG2CE.program(state.getProject(),BAG2CE.component(manifest,e.getKey()),this,monitor);
     programs.put(e.getKey(),p); transactions.put(p,p.startTransaction("Native Options styling"));
     for(var item:e.getValue().getAsJsonArray()) {
      var c=item.getAsJsonObject();var a=p.getAddressFactory().getDefaultAddressSpace().getAddress(c.get("address").getAsString());
      byte[] expected=HexFormat.of().parseHex(c.get(already?"new":"old").getAsString()),actual=new byte[expected.length];
      if(p.getMemory().getBytes(a,actual)!=expected.length || !Arrays.equals(expected,actual))
       throw new IllegalStateException("Guard failed at "+a);
     }
    }
    for(var e:plan.getAsJsonObject("changes").entrySet()) {
     Program p=programs.get(e.getKey());var api=new FlatProgramAPI(p,monitor);
     for(var item:e.getValue().getAsJsonArray()) {
      var c=item.getAsJsonObject();var a=p.getAddressFactory().getDefaultAddressSpace().getAddress(c.get("address").getAsString());
      byte[] next=HexFormat.of().parseHex(c.get("new").getAsString());
      api.clearListing(a,a.add(next.length-1)); p.getMemory().setBytes(a,next);
      if(c.get("disassemble").getAsBoolean())api.disassemble(a);
     }
    }
    Program p=programs.get("CE Options Menus");var api=new FlatProgramAPI(p,monitor);
    for(var e:plan.getAsJsonObject("menu_symbols").entrySet()) {
     var a=p.getAddressFactory().getDefaultAddressSpace().getAddress(e.getValue().getAsString());
     if(e.getKey().equals("CE_RepeatRivalsLabel"))api.createLabel(a,e.getKey(),true);
     else {
      // Only these three owned CE helpers are renamed/recreated. Retail analysis stays intact.
      var obsolete=new ArrayList<ghidra.program.model.address.Address>();
      for(var f:p.getFunctionManager().getFunctions(true))
       if(f.getName().equals(e.getKey()) && !f.getEntryPoint().equals(a))obsolete.add(f.getEntryPoint());
      for(var at:obsolete)p.getFunctionManager().removeFunction(at);
      api.disassemble(a);var f=p.getFunctionManager().getFunctionAt(a);
      if(f==null)f=api.createFunction(a,e.getKey());
      if(f!=null)f.setName(e.getKey(),SourceType.USER_DEFINED);
      api.setPlateComment(a,"New CE C: tools/options_menus/rivals_menu.c. Retail Vibration style, docs/OPTIONS_STYLE.md.");
     }
    }
    success=true;
   } finally {
    for(var e:transactions.entrySet())e.getKey().endTransaction(e.getValue(),success);
    for(Program p:programs.values()) {
     if(success && p.isChanged()) {
      for(int attempt=0;p.getCurrentTransactionInfo()!=null && attempt<50;attempt++)Thread.sleep(200);
      println("Saving "+p.getName()+", transaction: "+p.getCurrentTransactionInfo());
      p.save("Native Options styling",monitor);
     }
     p.release(this);
    }
   }
   BAG2CE.export(state.getProject(),root,this,monitor);
   Files.writeString(root.resolve("decomp/widescreen/menu_import.json"),BAG2CE.JSON.toJson(plan.get("wide_receipt"))+"\n");
   Files.writeString(root.resolve("decomp/controller_remapping/imported.json"),BAG2CE.JSON.toJson(plan.get("remap_receipt"))+"\n");
   println("Imported and exported native Options styling; all guards passed.");
  }
 }
}
