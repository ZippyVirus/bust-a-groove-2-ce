// Import the current CE components into a named, editable Ghidra workspace.
// Existing research programs and existing CE workspace programs are preserved.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Set Up Workspace
import java.io.*;
import java.nio.file.*;
import com.google.gson.*;
import ghidra.app.script.GhidraScript;
import ghidra.framework.model.*;
import ghidra.program.database.ProgramDB;
import ghidra.program.flatapi.FlatProgramAPI;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class BAG2CE_Setup extends GhidraScript {
    private void label(Program p,long a,String name,String comment) throws Exception {
        Address at=p.getAddressFactory().getDefaultAddressSpace().getAddress(a);
        p.getSymbolTable().createLabel(at,name,SourceType.USER_DEFINED);
        p.getListing().setComment(at,CodeUnit.PLATE_COMMENT,comment);
    }
    private void function(Program p,long a,String name) throws Exception {
        label(p,a,name,"BAG2 CE: " + name);
        FlatProgramAPI api=new FlatProgramAPI(p,monitor);
        Address at=p.getAddressFactory().getDefaultAddressSpace().getAddress(a);
        api.disassemble(at);api.createFunction(at,name);
    }
    @Override public void run() throws Exception {
        if (!state.getProject().getName().equals("BAG2CE_Studio"))
            throw new IOException("Open the BAG2CE_Studio project. This script will not change the research projects.");
        Path root=BAG2CE.root(this);
        JsonObject m=BAG2CE.manifest(root);
        DomainFolder project=state.getProject().getProjectData().getRootFolder();
        DomainFolder folder=project.getFolder("CE Workspace");
        if (folder==null) folder=project.createFolder("CE Workspace");
        Language lang=getLanguage(new LanguageID("MIPS:LE:32:default"));
        for (JsonElement e:m.getAsJsonArray("components")) {
            monitor.checkCancelled();
            JsonObject c=e.getAsJsonObject();String name=c.get("name").getAsString();
            String[] parts=c.get("project_path").getAsString().substring(1).split("/");
            DomainFolder destination=project;
            for(int i=0;i<parts.length-1;i++) {
                DomainFolder next=destination.getFolder(parts[i]);
                destination=next==null?destination.createFolder(parts[i]):next;
            }
            if (destination.getFile(name)!=null) { println("Preserved existing workspace: "+name);continue; }
            byte[] bytes=Files.readAllBytes(Paths.get(c.get("baseline").getAsString()));
            if (!BAG2CE.sha(bytes).equals(c.get("baseline_sha256").getAsString()))
                throw new IOException("Baseline digest mismatch: "+name);
            Program p=new ProgramDB(name,lang,lang.getDefaultCompilerSpec(),this);
            int transaction=p.startTransaction("Import CE workspace");
            boolean success=false;
            try {
                Address base=p.getAddressFactory().getDefaultAddressSpace().getAddress(BAG2CE.base(c));
                p.setImageBase(base,true);
                var block=p.getMemory().createInitializedBlock("Editable CE bytes",base,new ByteArrayInputStream(bytes),bytes.length,monitor,false);
                block.setRead(true);block.setWrite(true);block.setExecute(!name.equals("Select Extension"));
                p.getOptions(Program.PROGRAM_INFO).setString("BAG2 CE baseline",c.get("baseline_sha256").getAsString());
                p.getOptions(Program.PROGRAM_INFO).setString("BAG2 CE file",c.get("file").getAsString());
                p.getOptions(Program.PROGRAM_INFO).setString("BAG2 CE locator",c.get("locator").toString());
                if(c.has("mapping_evidence"))
                    p.getOptions(Program.PROGRAM_INFO).setString("BAG2 CE mapping evidence",c.get("mapping_evidence").getAsString());
                label(p,BAG2CE.base(c),"CE_Component_Start","Edit this component in Ghidra. Run BAG2CE_BuildCandidate to export byte edits and rebuild. Labels/comments do not change the game. Original research is outside /CE Workspace.");
                if(c.has("mapping_evidence"))
                    p.getListing().setComment(base,CodeUnit.PLATE_COMMENT,"BAG2 CE: "+name+"\nDisc location: "+c.get("locator")+"\n"+c.get("mapping_evidence").getAsString()+"\n"+c.get("address_status").getAsString()+"\nInitialized bytes are editable and build-mapped. Runtime-only BSS is not stored here. Run BAG2CE_Workspace to navigate or review changes.");
                if (name.equals("Main Executable")) {
                    function(p,0x80038270L,"PS1_Startup");function(p,0x8001E840L,"Game_Main");
                    label(p,0x8004F778L,"Game_State_Functions","Pairs are consecutive init/update state entries; current state is at 8005E7B4.");
                    label(p,0x8005E7B4L,"Current_Game_State","Character select update = 13; this is a runtime value.");
                }
                if (name.equals("Character Select")) {
                    function(p,0x8008F76CL,"CharacterSelect_Init");function(p,0x8008F9B0L,"CharacterSelect_Update");
                    function(p,0x80092218L,"IconGroup_SetPosition");function(p,0x80092274L,"IconGrid_Initialize");
                    function(p,0x800926B4L,"CharacterSelect_LoadUnlocks");function(p,0x80092988L,"IconGrid_Draw");
                    function(p,0x80092A94L,"IconGrid_DrawCursor");
                    long[] setters={0x8008F88CL,0x8008F8D4L,0x8008F95CL};
                    for (int i=0;i<setters.length;i++) label(p,setters[i],"GridY_Setter_"+(i+1),"addiu a2,zero,Y. Use BAG2CE_GridPosition to update all three callers together.");
                    label(p,0x80097000L,"Runtime_IconGroup","Runtime-only BSS: signed short X at +0; signed short Y at +2. Not a disc-backed data value. Edit the GridY setters for a permanent change.");
                }
                if (name.equals("Select Extension")) {
                    function(p,0x800A2000L,"CE_Select_LoadIconsAndDescriptors");
                    // Tables remain data; only the injected-code areas are executable.
                    StructureDataType uv=new StructureDataType("IconUV",0);
                    uv.add(ByteDataType.dataType,"u",null);uv.add(ByteDataType.dataType,"v",null);
                    uv.add(ByteDataType.dataType,"width",null);uv.add(ByteDataType.dataType,"height",null);
                    Address grid=p.getAddressFactory().getDefaultAddressSpace().getAddress(0x800A2800L);
                    p.getListing().createData(grid,new ArrayDataType(ShortDataType.dataType,28,2));
                    label(p,0x800A2800L,"Select_Grid_ObjectIDs","6 rows x 4 columns, followed by one zero sentinel row. Values are object index + 1; zero is empty.");
                    p.getListing().createData(p.getAddressFactory().getDefaultAddressSpace().getAddress(0x800A2840L),new ArrayDataType(uv,24,4));
                    label(p,0x800A2840L,"Select_Icon_UV","24 rectangles into the 44x28 icon atlas. A sprite is column-major in the seven-row source sheet.");
                }
                success=true;
            } finally {p.endTransaction(transaction,success);}
            try { if (success) {destination.createFile(name,p,monitor);println("Imported "+c.get("project_path").getAsString());} }
            finally {p.release(this);}
        }
        println("CE Workspace ready. Run BAG2CE_Workspace for the component browser, change review and build action.");
    }
}
