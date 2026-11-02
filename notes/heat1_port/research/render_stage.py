"""Offline render of the ported stage model: wraps BAG2_build/generated/heat1/stage/stage.dfs as entry 0
of a one-row archive, exports /0/8 (the converted model) with tools/bag2gltf.py (textures from the
package's own TIMs) and previews it with tools/glbpreview.py. Gas-O's render_stage.py with his child.
Output: BAG2_build/generated/heat1/stage/preview/ (copy kept as stage_model.png next to this script)."""
import shutil, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
out = ROOT/'BAG2_build/generated/heat1/stage/preview'; out.mkdir(parents=True, exist_ok=True)
pkg = (ROOT/'BAG2_build/generated/heat1/stage/stage.dfs').read_bytes()
(out/'stage_test.bin').write_bytes(f.dfs([pkg]))
subprocess.run([sys.executable, str(ROOT/'tools/bag2gltf.py'), str(out/'stage_test.bin'), str(out), '/0/8', '--no-anim'], check=True)
subprocess.run([sys.executable, str(ROOT/'tools/glbpreview.py'), str(out/'bag2_0_8.glb'), str(out/'stage_model.png'), '--size', '500'], check=True)
shutil.copy(out/'stage_model.png', Path(__file__).parent/'stage_model.png')
