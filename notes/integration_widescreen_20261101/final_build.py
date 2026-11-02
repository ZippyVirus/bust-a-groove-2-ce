"""Rebuild candidate from the final commit; it must reproduce the tested disc. Then finalize leaves it running on 2346."""
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
IMG = ROOT/'BAG2_build/candidate'
sys.path[:0] = [str(ROOT/'tools')]
from duckstation_http import NativeMCP

tested = json.loads((HERE/'candidate_image.json').read_text())['bin_sha256']
for port in (2351, 2346):
    with NativeMCP(f'http://127.0.0.1:{port}/mcp', timeout=60) as c:
        print(port, next(x['text'] for x in c.call('shutdown_system', dict(save_resume_state=False))['content'])[:60], flush=True)
for attempt in range(12):
    time.sleep(10)
    log = HERE/'build_final.log'
    with log.open('w') as f:
        rc = subprocess.run([sys.executable, 'tools/ce_build.py', 'build', '--experiment', 'community'],
                            cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode
    text = log.read_text(errors='replace')
    print('build attempt', attempt+1, 'exit', rc, flush=True)
    if rc == 0:
        break
    if 'busy' not in text and 'output image' not in text:
        sys.exit('build failed')
else:
    sys.exit('build never succeeded')
sha = hashlib.sha256((IMG/'BAG2CE_USA.bin').read_bytes()).hexdigest()
print('BIN', sha, 'same as tested:', sha == tested, flush=True)
if sha != tested:
    sys.exit('final build differs from the tested disc')
rc = subprocess.run([sys.executable, 'notes/integration_widescreen_20261101/finalize.py'], cwd=ROOT).returncode
print('finalize exit', rc, flush=True)
sys.exit(rc)
