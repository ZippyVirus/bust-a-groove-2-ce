// Import a reviewed byte delta (another checkout's exported edits) into canonical Studio.
//@category BAG2 CE
// Arguments: <project root> <delta.json>. The delta lists, per workspace component, guarded ranges
// {address, old, new}. Every old range is checked against the live program before any program is
// written; one conflict leaves Studio unchanged. Ranges that held instructions are cleared and
// disassembled again inside the range; data ranges keep their definitions. Analysis is preserved.
// Added 2026-11-23 (CE tooling, new) for candidate -> Studio reconciliation.
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Program;
import com.google.gson.*;
import java.nio.file.*;
import java.util.*;

public class BAG2CE_ImportEditsDelta extends GhidraScript {
    @Override public void run() throws Exception {
        Path root=BAG2CE.root(this);
        String[] args=getScriptArgs();
        if(args.length<2)throw new IllegalArgumentException("Arguments: <project root> <delta.json>");
        if(!state.getProject().getName().equals("BAG2CE_Studio"))
            throw new IllegalStateException("Open BAG2CE_Studio first.");
        JsonObject delta=JsonParser.parseString(Files.readString(Paths.get(args[1]))).getAsJsonObject();
        if(delta.get("schema").getAsInt()!=1)throw new IllegalStateException("Unknown delta schema");
        JsonObject manifest=BAG2CE.manifest(root);
        Map<String,Program> programs=new LinkedHashMap<>();
        Map<Program,Integer> transactions=new LinkedHashMap<>();
        boolean success=false;
        int ranges=0, recoded=0;
        try {
            for(JsonElement ce:delta.getAsJsonArray("components")) {
                JsonObject c=ce.getAsJsonObject();String name=c.get("name").getAsString();
                Program p=BAG2CE.program(state.getProject(),BAG2CE.component(manifest,name),this,monitor);
                programs.put(name,p);
                for(JsonElement e:c.getAsJsonArray("changes")) {
                    JsonObject r=e.getAsJsonObject();
                    Address at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(r.get("address").getAsString(),16));
                    byte[] old=HexFormat.of().parseHex(r.get("old").getAsString()), next=HexFormat.of().parseHex(r.get("new").getAsString());
                    byte[] actual=new byte[old.length];
                    if(old.length==0 || old.length!=next.length || p.getMemory().getBytes(at,actual)!=old.length || !Arrays.equals(actual,old))
                        throw new IllegalStateException("Live Studio differs from the delta's expected bytes: "+name+" "+at+". Nothing imported.");
                }
            }
            for(Program p:programs.values())transactions.put(p,p.startTransaction("Import reviewed edits delta"));
            for(JsonElement ce:delta.getAsJsonArray("components")) {
                JsonObject c=ce.getAsJsonObject();Program p=programs.get(c.get("name").getAsString());
                var listing=p.getListing();
                for(JsonElement e:c.getAsJsonArray("changes")) {
                    JsonObject r=e.getAsJsonObject();
                    Address at=p.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(r.get("address").getAsString(),16));
                    byte[] next=HexFormat.of().parseHex(r.get("new").getAsString());
                    Address end=at.add(next.length-1);
                    Address lo=at, hi=end; boolean code=false;
                    CodeUnit first=listing.getCodeUnitContaining(at), last=listing.getCodeUnitContaining(end);
                    if(first!=null && first.getMinAddress().compareTo(lo)<0)lo=first.getMinAddress();
                    if(last!=null && last.getMaxAddress().compareTo(hi)>0)hi=last.getMaxAddress();
                    for(Instruction i:listing.getInstructions(new AddressSet(lo,hi),true)){code=true;break;}
                    if(code)listing.clearCodeUnits(lo,hi,false);
                    p.getMemory().setBytes(at,next);
                    if(code){
                        AddressSet set=new AddressSet(lo,hi);
                        new DisassembleCommand(set,set,true).applyTo(p,monitor);
                        recoded++;
                    }
                    ranges++;
                }
            }
            success=true;
        } finally {
            for(var entry:transactions.entrySet())entry.getKey().endTransaction(entry.getValue(),success);
            try {
                if(success)for(Program p:programs.values())
                    if(p.isChanged() && p.getCurrentTransactionInfo()==null)
                        p.save("Import reviewed edits delta",monitor);
            } finally {
                for(Program p:programs.values())p.release(this);
            }
        }
        println("Imported "+ranges+" ranges in "+programs.size()+" components ("+recoded+" code ranges disassembled again).");
    }
}
