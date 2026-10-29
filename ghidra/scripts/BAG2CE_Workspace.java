// Browse the unified CE project, review live byte changes, and build a candidate.
//@category BAG2 CE
//@menupath Tools.BAG2 CE.Workspace
import java.awt.*;
import java.awt.event.*;
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.atomic.AtomicBoolean;
import javax.swing.*;
import javax.swing.event.*;
import javax.swing.table.*;
import com.google.gson.*;
import docking.ComponentProvider;
import ghidra.app.script.GhidraScript;
import ghidra.app.services.ProgramManager;
import ghidra.framework.plugintool.ComponentProviderAdapter;
import ghidra.program.model.listing.Program;
import ghidra.util.task.TaskMonitor;

public class BAG2CE_Workspace extends GhidraScript {
    @Override public void run() throws Exception {
        if(!state.getProject().getName().equals("BAG2CE_Studio"))
            throw new IllegalStateException("Open BAG2CE_Studio first.");
        Path root=BAG2CE.root(this);JsonObject manifest=BAG2CE.manifest(root);
        ghidra.util.Swing.runNow(()->{
            ComponentProvider existing=state.getTool().getComponentProvider("BAG2 CE Workspace");
            if(existing!=null)state.getTool().showComponentProvider(existing,true);
            else new Workspace(this,root,manifest).setVisible(true);
        });
    }
    static class Workspace extends ComponentProviderAdapter {
        final BAG2CE_Workspace script;
        final Path root;
        final JsonObject manifest;
        final JPanel panel=new JPanel(new BorderLayout(8,8));
        final JLabel status=new JLabel("Choose a component, then Open selected. Double-click also opens it.");
        final JTable table;
        final JTextArea info=new JTextArea();
        final ArrayList<JsonObject> components=new ArrayList<>();
        final AtomicBoolean busy=new AtomicBoolean();
        Workspace(BAG2CE_Workspace script,Path root,JsonObject manifest) {
            super(script.getState().getTool(),"BAG2 CE Workspace","BAG2 CE");
            this.script=script;this.root=root;this.manifest=manifest;
            setTitle("BAG2 CE Workspace");
            JPanel top=new JPanel(new BorderLayout(6,6));
            top.add(new JLabel("<html><b>One project. Edit bytes in Ghidra, review them, build, then cold-boot and test.</b><br>"+
                "Original files supply the rest of the game. Asset conversion and disc packing run behind Build Candidate.</html>"),BorderLayout.NORTH);
            JTextField search=new JTextField();search.setToolTipText("Search a character, stage, ending, program or archive entry");
            JPanel find=new JPanel(new BorderLayout(5,5));find.add(new JLabel("Find:"),BorderLayout.WEST);find.add(search);top.add(find);
            panel.setBorder(BorderFactory.createEmptyBorder(10,10,10,10));panel.add(top,BorderLayout.NORTH);
            DefaultTableModel model=new DefaultTableModel(new String[]{"Area","Program","Disc location","RAM base"},0) {
                public boolean isCellEditable(int row,int column){return false;}
            };
            for(JsonElement e:manifest.getAsJsonArray("components")) {
                JsonObject c=e.getAsJsonObject();components.add(c);
                String path=c.get("project_path").getAsString();
                String area=path.substring("/CE Workspace/".length());int slash=area.lastIndexOf('/');
                area=slash<0?"Shared code":area.substring(0,slash);
                JsonObject loc=c.getAsJsonObject("locator");
                String kind=loc.get("kind").getAsString();
                String location=kind.equals("exe")?"SLUS_011.59":kind.equals("packed")?
                    "BUST2.BIN packed at "+loc.get("stream").getAsString()+" (unpacked to "+loc.get("load").getAsString()+")":
                    "BUST2.BIN "+(loc.has("path")?loc.get("path"):loc.get("entry"));
                model.addRow(new Object[]{area,c.get("name").getAsString(),location,c.get("base").getAsString()});
            }
            table=new JTable(model);table.setSelectionMode(ListSelectionModel.SINGLE_SELECTION);table.setAutoCreateRowSorter(true);
            table.setRowHeight(24);
            TableRowSorter<TableModel> sorter=new TableRowSorter<>(model);table.setRowSorter(sorter);
            search.getDocument().addDocumentListener(new DocumentListener(){
                void update(){String q=search.getText().trim();sorter.setRowFilter(q.isEmpty()?null:RowFilter.regexFilter("(?i)"+java.util.regex.Pattern.quote(q)));}
                public void insertUpdate(DocumentEvent e){update();}public void removeUpdate(DocumentEvent e){update();}public void changedUpdate(DocumentEvent e){update();}
            });
            table.getSelectionModel().addListSelectionListener(e->describe());
            table.addMouseListener(new MouseAdapter(){public void mouseClicked(MouseEvent e){if(e.getClickCount()==2)open();}});
            info.setEditable(false);info.setLineWrap(true);info.setWrapStyleWord(true);info.setRows(7);
            info.setText("All mapped code is in this project, including per-character and per-stage overlays.\n\n"+
                "Choose Hiro under Stages for Hiro's stage-specific code. Shared gameplay remains under Stage Play and Main Executable.\n\n"+
                "These imports include code and embedded tables. Textures, models, animations and audio still use asset tools; see the guide for current limits.");
            JSplitPane split=new JSplitPane(JSplitPane.VERTICAL_SPLIT,new JScrollPane(table),new JScrollPane(info));split.setResizeWeight(.72);panel.add(split);
            JPanel bottom=new JPanel(new BorderLayout(5,5));JPanel buttons=new JPanel(new FlowLayout(FlowLayout.LEFT));
            button(buttons,"Open selected",()->open());
            button(buttons,"Review changes",()->work("Reviewing live byte edits",()->{
                String report=BAG2CE.review(manifest,BAG2CE.export(script.getState().getProject(),root,this,TaskMonitor.DUMMY,false));
                ghidra.util.Swing.runNow(()->showReport(report));
            }));
            button(buttons,"Build Candidate",()->work("Building candidate. Progress appears in the Ghidra console",()->{
                script.runScript(root.resolve("ghidra/scripts/BAG2CE_BuildCandidate.java").toString(),new String[]{root.toString()});
            }));
            button(buttons,"Read the guide",()->{
                try{Desktop.getDesktop().open(root.resolve("docs/STUDIO_GUIDE.md").toFile());}catch(Exception ex){error(ex);}
            });
            bottom.add(buttons,BorderLayout.NORTH);bottom.add(status,BorderLayout.SOUTH);panel.add(bottom,BorderLayout.SOUTH);
            panel.setPreferredSize(new Dimension(900,650));addToTool();
        }
        void button(JPanel target,String title,Runnable action){JButton b=new JButton(title);b.addActionListener(e->action.run());target.add(b);}
        JsonObject selected(){int row=table.getSelectedRow();return row<0?null:components.get(table.convertRowIndexToModel(row));}
        void describe(){JsonObject c=selected();if(c==null)return;
            info.setText(c.get("name").getAsString()+"\nProject: "+c.get("project_path").getAsString()+
                "\nDisc file: "+c.get("file").getAsString()+"; location: "+c.get("locator")+
                "\nRAM base: "+c.get("base").getAsString()+"; editable length: "+c.get("size").getAsInt()+" bytes"+
                (c.has("mapping_evidence")?"\n"+c.get("mapping_evidence").getAsString()+"\n"+c.get("address_status").getAsString():"\nExisting CE component. Original baseline and analysis preserved.")+
                "\nPatch Instruction edits assembly. Edit Bytes changes data. Editing decompiler text does not compile new C code.");
            info.setCaretPosition(0);
        }
        void open(){JsonObject c=selected();if(c==null){status.setText("Select a component first.");return;}
            work("Opening "+c.get("name").getAsString(),()->{
                Program p=BAG2CE.program(script.getState().getProject(),c,this,TaskMonitor.DUMMY);
                try{ghidra.util.Swing.runNow(()->{
                    ghidra.program.util.GhidraProgramUtilities.markProgramNotToAskToAnalyze(p);
                    script.getState().getTool().getService(ProgramManager.class).openProgram(p);
                });}finally{p.release(this);}
            });
        }
        interface Job {void run() throws Exception;}
        void work(String label,Job job){if(!busy.compareAndSet(false,true)){status.setText("A workspace action is already running.");return;}
            status.setText(label+"...");Thread worker=new Thread(()->{
                try{job.run();ghidra.util.Swing.runLater(()->status.setText(label+": complete. A build still requires runtime testing."));}
                catch(Exception e){ghidra.util.Swing.runLater(()->error(e));}
                finally{busy.set(false);}
            },"BAG2 CE Workspace action");worker.setDaemon(true);worker.start();
        }
        void error(Exception ex){status.setText("Failed: "+ex.getMessage());script.printerr(ex.toString());}
        void showReport(String text){JTextArea report=new JTextArea(text,30,100);report.setEditable(false);report.setFont(new Font(Font.MONOSPACED,Font.PLAIN,12));report.setCaretPosition(0);
            JDialog dialog=new JDialog((Frame)null,"BAG2 CE byte changes",false);dialog.add(new JScrollPane(report));dialog.pack();dialog.setLocationRelativeTo(panel);dialog.setVisible(true);
        }
        @Override public JComponent getComponent(){return panel;}
        @Override public void closeComponent(){removeFromTool();}
    }
}
