// Build the registered isolated widescreen regression disc through the required wrapper.
//@category BAG2 CE
import ghidra.app.script.GhidraScript;
import java.nio.file.*;
import java.util.*;
public class BAG2CE_BuildWidescreenTest extends GhidraScript {
 public void run() throws Exception {
  Path root=BAG2CE.root(this);
  // Do not export shared programs or touch candidate while the Heat client owns it.
  Path source=root.resolve(".claude/worktrees/widescreen");
  Path out=source.resolve("BAG2_build/tests/widescreen-followup-20261102");
  var manifest=BAG2CE.manifest(source);
  List<String> cmd=new ArrayList<>();cmd.add(manifest.get("python").getAsString());
  cmd.add(source.resolve("tools/ce_build.py").toString());cmd.add("build");
  for(var exp:manifest.getAsJsonObject("profile").getAsJsonArray("experiments")) {
   cmd.add("--experiment");cmd.add(exp.getAsString());
  }
  cmd.add("--out");cmd.add(out.toString());
  var builder=new ProcessBuilder(cmd).directory(source.toFile()).redirectErrorStream(true);
  builder.environment().put("PYTHONIOENCODING","utf-8");
  builder.environment().put("BAG2CE_MAIN",source.toString());
  builder.redirectOutput(root.resolve("notes/widescreen_followup_20261102/isolated_build.log").toFile());
  int code=builder.start().waitFor();
  if(code!=0)throw new IllegalStateException("Isolated build failed: see isolated_build.log (exit "+code+")");
  println("Built isolated widescreen regression image: "+out);
 }
}
