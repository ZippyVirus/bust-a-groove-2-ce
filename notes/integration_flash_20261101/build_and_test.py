"""Stop this task's private emulation, rebuild the test image, refuse to test a stale one, run everything."""
import hashlib, json, subprocess, sys, time, os
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; IMG = ROOT/'BAG2_build/tests/integration-flash'
sys.path[:0] = [str(HERE), str(ROOT/'tools')]
import mcp_client
with mcp_client.NativeMCP('http://127.0.0.1:2351/mcp') as c:
    print(str(c.call('shutdown_system', dict(save_resume_state=False)))[:90], flush=True)
before = (IMG/'BUILD.json').read_bytes() if (IMG/'BUILD.json').exists() else b''
for attempt in range(12):
    time.sleep(10)
    log = HERE/'build_test.log'
    with log.open('w') as f:
        rc = subprocess.run([sys.executable, 'tools/ce_build.py', 'build', '--experiment', 'community', '--out', str(IMG)], cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode
    text = log.read_text(errors='replace')
    print('build attempt', attempt+1, 'exit', rc, [l[:90] for l in text.splitlines() if l.startswith(('ERROR', 'FAIL')) or 'is busy' in l or 'compatibility checks' in l], flush=True)
    if rc == 0: break
    if 'busy' not in text and 'output image' not in text: sys.exit('build failed')
else:
    sys.exit('build never succeeded')
b = json.loads((IMG/'BUILD.json').read_text())
sha = hashlib.sha256((IMG/'BAG2CE_USA.bin').read_bytes()).hexdigest()
assert sha == b['BAG2CE_USA.bin'] and (IMG/'BUILD.json').read_bytes() != before, 'image not rebuilt'
print('BIN', sha, flush=True)
head = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
(HERE/'test_image.json').write_text(json.dumps(dict(bin_sha256=sha, source_commit=head), indent=2)+'\n')
fails = 0
def step(label, *args, log):
    global fails
    with (HERE/log).open('w') as f:
        rc = subprocess.run([sys.executable, *args], cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode
    tail = (HERE/log).read_text(errors='replace').splitlines()[-1:] or ['']
    print(label, 'exit', rc, tail[0][:100], flush=True)
    fails += rc != 0
F = 'notes/integration_flash_20261101/'
step('shades', F+'shades.py', log='shades.log')
step('guidance', F+'guidance_runtime.py', log='guidance.log')
for c in 'release1p release2p frida1p practice danceview pool debug challenger mirror'.split():
    step('select '+c, F+'select_runtime.py', c, log=f'select_{c}.log')
print('FAILS', fails, flush=True)
sys.exit(1 if fails else 0)
