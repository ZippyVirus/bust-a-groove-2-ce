import java.util.List;
import ghidra.GhidraApplicationLayout;
import ghidra.GhidraRun;
import ghidra.framework.main.AppInfo;

/** Open Studio and its CodeBrowser directly, avoiding URL/path escaping. */
public class CEOpenStudio extends GhidraRun {
    public void launch(GhidraApplicationLayout layout,String[] args) {
        super.launch(layout,args);
        javax.swing.Timer timer=new javax.swing.Timer(500,null);
        timer.addActionListener(event-> {
            var project=AppInfo.getActiveProject();
            if(project==null || !project.getName().equals("BAG2CE_Studio"))return;
            timer.stop();
            var file=project.getProjectData().getFile("/CE Workspace/Character Select");
            if(file!=null)project.getToolServices().launchDefaultTool(List.of(file));
        });
        timer.start();
    }
}
