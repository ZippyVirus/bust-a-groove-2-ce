"""Offline render of the ported stage model: wraps BAG2_build/generated/gaso/stage/stage.dfs as entry 0
of a one-row archive, exports /0/5 with tools/bag2gltf.py (textures from the package's own TIMs) and
previews it with tools/glbpreview.py. Output: BAG2_build/generated/gaso/stage/preview/."""
import subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
out = ROOT/'BAG2_build/generated/gaso/stage/preview'; out.mkdir(parents=True, exist_ok=True)
pkg = (ROOT/'BAG2_build/generated/gaso/stage/stage.dfs').read_bytes()
(out/'stage_test.bin').write_bytes(f.dfs([pkg]))
subprocess.run([sys.executable, str(ROOT/'tools/bag2gltf.py'), str(out/'stage_test.bin'), str(out), '/0/5', '--no-anim'], check=True)
subprocess.run([sys.executable, str(ROOT/'tools/glbpreview.py'), str(out/'bag2_0_5.glb'), str(out/'stage_model.png'), '--size', '500'], check=True)
