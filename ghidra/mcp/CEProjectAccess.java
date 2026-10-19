package com.lauriewired.ghidramcp.http;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.atomic.AtomicBoolean;
import com.google.gson.*;
import com.lauriewired.ghidramcp.gui.GuiProgramProvider;
import ghidra.app.services.ProgramManager;
import ghidra.app.script.*;
import ghidra.framework.model.*;
import ghidra.framework.plugintool.PluginTool;
import ghidra.program.flatapi.FlatProgramAPI;
import ghidra.program.model.listing.Program;
import ghidra.util.task.TaskMonitor;
import generic.jar.ResourceFile;
import java.awt.Component;
import java.awt.Container;
import java.awt.Dialog;
import java.awt.Window;
import javax.swing.*;

/** Project-wide GUI access for CE. Never substitutes a headless project. */
public final class CEProjectAccess {
    private final GuiProgramProvider provider;
    private final AtomicBoolean busy = new AtomicBoolean();
    private volatile Map<String,Object> job = Map.of("state","idle");
    public CEProjectAccess(GuiProgramProvider provider) { this.provider=provider; }
    private PluginTool tool() { return provider.ceTool(); }
    private Project project() {
        Project p=tool().getProject();
        if(p==null || !p.getName().equals("BAG2CE_Studio"))
            throw new IllegalStateException("Open BAG2CE_Studio. No other project will be modified.");
        return p;
    }
    private void available() {
        project();
        if(busy.get())throw new IllegalStateException("CE build/export is running; wait for the job before editing.");
    }
    private DomainFile file(String path) {
        if(!path.startsWith("/CE Workspace/") || path.contains(".."))
            throw new IllegalArgumentException("Use an absolute /CE Workspace/ program path.");
        DomainFile f=project().getProjectData().getFile(path);
        if(f==null || !Program.class.isAssignableFrom(f.getDomainObjectClass()))
            throw new IllegalArgumentException("No program at "+path);
        return f;
    }
    private Program open(String path) {
        try {
            Program p=(Program)file(path).getDomainObject(this,false,false,TaskMonitor.DUMMY);
            try {
                ghidra.program.util.GhidraProgramUtilities.markProgramNotToAskToAnalyze(p);
                tool().getService(ProgramManager.class).openProgram(p,ProgramManager.OPEN_CURRENT);
                return p;
            } finally {p.release(this);}
        } catch(Exception e) {throw new IllegalStateException("Cannot open "+path,e);}
    }
    private void collect(DomainFolder folder,List<Map<String,Object>> out) {
        for(DomainFile f:folder.getFiles())
            out.add(Map.of("path",f.getPathname(),"type",f.getContentType(),"open",f.isOpen()));
        for(DomainFolder child:folder.getFolders())collect(child,out);
    }
    public Object list() {
        return provider.runWrite(()-> {
            var rows=new ArrayList<Map<String,Object>>();
            collect(project().getProjectData().getRootFolder(),rows);
            return Map.of("project",project().getName(),"programs",rows,"job",job);
        });
    }
    public Object select(Request q) {
        return provider.runWrite(()-> {
            available();Program p=open(q.required("path"));
            tool().getService(ProgramManager.class).setCurrentProgram(p);
            return Map.of("path",p.getDomainFile().getPathname(),"name",p.getName());
        });
    }
    public Object patch(Request q) {
        return provider.runWrite(()-> {
            available();Program p=open(q.required("path"));
            JsonArray edits=JsonParser.parseString(q.required("changes")).getAsJsonArray();
            if(edits.isEmpty() || edits.size()>256)throw new IllegalArgumentException("Use 1-256 edits per transaction.");
            List<long[]> ranges=new ArrayList<>();
            try {
                for(var element:edits) {
                    JsonObject e=element.getAsJsonObject();
                    var a=p.getAddressFactory().getAddress(e.get("address").getAsString().replaceFirst("^0[xX]", ""));
                    byte[] old=HexFormat.of().parseHex(e.get("old").getAsString().replace(" ",""));
                    byte[] next=HexFormat.of().parseHex(e.get("new").getAsString().replace(" ",""));
                    if(a==null || old.length==0 || old.length!=next.length || old.length>4096)
                        throw new IllegalArgumentException("Invalid address or unequal/oversized edit.");
                    long start=a.getOffset(),end=start+old.length;
                    for(long[] r:ranges)if(start<r[1] && r[0]<end)throw new IllegalArgumentException("Overlapping edits.");
                    ranges.add(new long[]{start,end});
                    byte[] actual=new byte[old.length];
                    if(p.getMemory().getBytes(a,actual)!=old.length || !Arrays.equals(actual,old))
                        throw new IllegalStateException("Expected bytes differ at "+a+". Nothing changed.");
                }
                int tx=p.startTransaction("Guarded GhidraMCP CE byte edits");boolean ok=false;
                try {
                    FlatProgramAPI api=new FlatProgramAPI(p,TaskMonitor.DUMMY);
                    for(var element:edits) {
                        JsonObject e=element.getAsJsonObject();
                        var a=p.getAddressFactory().getAddress(e.get("address").getAsString().replaceFirst("^0[xX]", ""));
                        byte[] next=HexFormat.of().parseHex(e.get("new").getAsString().replace(" ",""));
                        boolean code=e.has("disassemble") && e.get("disassemble").getAsBoolean();
                        if(code)api.clearListing(a,a.add(next.length-1));
                        p.getMemory().setBytes(a,next);
                        if(code)api.disassemble(a);
                    }
                    ok=true;
                } finally { p.endTransaction(tx,ok); }
                return Map.of("path",p.getDomainFile().getPathname(),"changes",edits.size(),"saved",false);
            } catch(Exception e) { throw new IllegalStateException(e.getMessage(),e); }
        });
    }
    public Object save() {
        return provider.runWrite(()-> {
            available();int saved=0;
            try {
                for(Program p:tool().getService(ProgramManager.class).getAllOpenPrograms()) {
                    if(p.getDomainFile().getPathname().startsWith("/CE Workspace/") && p.isChanged()) {
                        p.save("Save GhidraMCP CE edits",TaskMonitor.DUMMY);saved++;
                    }
                }
                return Map.of("saved_programs",saved);
            } catch(Exception e) {throw new IllegalStateException(e);}
        });
    }
    public Object start(Request q) {
        String action=q.required("action");
        String script=switch(action) {
            case "export" -> "BAG2CE_ExportEdits.java";
            case "build" -> "BAG2CE_BuildCandidate.java";
            default -> throw new IllegalArgumentException("Action must be export or build.");
        };
        project();
        if(!busy.compareAndSet(false,true))throw new IllegalStateException("A CE job is already running.");
        job=Map.of("state","running","action",action);
        new Thread(()-> {
            StringWriter log=new StringWriter();
            try {
                Path root=Paths.get(Files.readString(Paths.get(System.getProperty("user.home"),"ghidra_scripts","BAG2CE_project.txt")).trim()).toRealPath();
                ResourceFile source=new ResourceFile(root.resolve("ghidra/scripts").resolve(script).toFile());
                GhidraScriptUtil.getBundleHost().add(new ResourceFile(root.resolve("ghidra/scripts").toFile()),true,false);
                GhidraScript runner=GhidraScriptUtil.getProvider(source).getScriptInstance(source,new PrintWriter(log,true));
                runner.setScriptArgs(new String[]{root.toString()});
                GhidraState state=provider.runWrite(()->new GhidraState(tool(),project(),provider.getProgram(),null,null,null));
                runner.execute(state,TaskMonitor.DUMMY,new PrintWriter(log,true));
                job=Map.of("state","complete","action",action,"log",log.toString());
            } catch(Throwable e) {
                job=Map.of("state","failed","action",action,"error",e.toString(),"log",log.toString());
            } finally {busy.set(false);}
        },"GhidraMCP-CE-"+action).start();
        return job;
    }
    public Object status() { return job; }

    private void dialogContents(Container container, java.util.List<String> text, java.util.List<JButton> buttons) {
        for(Component c:container.getComponents()) {
            if(!c.isVisible())continue;
            if(c instanceof JButton b)buttons.add(b);
            else if(c instanceof JLabel label && label.getText()!=null)text.add(label.getText());
            else if(c instanceof JTextArea area)text.add(area.getText());
            else if(c instanceof JTextPane pane)text.add(pane.getText());
            if(c instanceof Container nested)dialogContents(nested,text,buttons);
        }
    }
    public Object dialogs() {
        return provider.runWrite(()-> {
            project();var result=new ArrayList<Map<String,Object>>();
            for(Window window:Window.getWindows())if(window instanceof Dialog d && d.isShowing()) {
                var text=new ArrayList<String>();var buttons=new ArrayList<JButton>();
                dialogContents(d,text,buttons);
                result.add(Map.of("id",Integer.toHexString(System.identityHashCode(d)),"title",d.getTitle(),
                    "modal",d.isModal(),"text",text,"buttons",buttons.stream().filter(JButton::isShowing)
                        .map(b->Map.of("text",String.valueOf(b.getText()),"enabled",b.isEnabled())).toList()));
            }
            return Map.of("dialogs",result);
        });
    }
    public Object respond(Request q) {
        return provider.runWrite(()-> {
            project();String id=q.required("id"),choice=q.required("button");
            for(Window window:Window.getWindows())if(window instanceof Dialog d && d.isShowing()
                && Integer.toHexString(System.identityHashCode(d)).equals(id)) {
                var text=new ArrayList<String>();var buttons=new ArrayList<JButton>();dialogContents(d,text,buttons);
                var matches=buttons.stream().filter(b->b.isShowing() && b.isEnabled() && choice.equals(b.getText())).toList();
                if(matches.size()!=1)throw new IllegalArgumentException("Choose one enabled button exactly as listed by ghidra_dialogs.");
                SwingUtilities.invokeLater(()->matches.get(0).doClick());
                return Map.of("dialog",id,"button",choice,"queued",true);
            }
            throw new IllegalArgumentException("Dialog is no longer visible; inspect dialogs again.");
        });
    }
}
