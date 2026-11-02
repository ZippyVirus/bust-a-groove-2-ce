"""Stop emulation on 2346, build the combined candidate (refuses a stale image), run the regression union on it."""
import hashlib, json, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[1]; IMG = ROOT/'BAG2_build/candidate'
sys.path[:0] = [str(ROOT/'tools')]
from duckstation_http import NativeMCP
t = lambda r: next(c['text'] for c in r['content'] if c['type'] == 'text')
card = hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
prior = hashlib.sha256((IMG/'BAG2CE_USA.bin').read_bytes()).hexdigest()
(HERE/'initial.json').write_text(json.dumps(dict(card_sha256=card, prior_candidate=prior), indent=2)+'\n')
print('card', card[:16], 'prior', prior[:16], flush=True)
with NativeMCP('http://127.0.0.1:2346/mcp', timeout=60) as c:
    print(t(c.call('shutdown_system', dict(save_resume_state=False)))[:80], flush=True)
before = (IMG/'BUILD.json').read_bytes()
for attempt in range(12):
    time.sleep(10)
    log = HERE/'build.log'
    with log.open('w') as f:
        rc = subprocess.run([sys.executable, 'tools/ce_build.py', 'build', '--experiment', 'community'], cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode
    text = log.read_text(errors='replace')
    print('build attempt', attempt+1, 'exit', rc, [l[:90] for l in text.splitlines() if l.startswith(('ERROR', 'FAIL')) or 'is busy' in l or 'compatibility checks' in l], flush=True)
    if rc == 0: break
    if 'busy' not in text and 'output image' not in text: sys.exit('build failed')
else:
    sys.exit('build never succeeded')
b = json.loads((IMG/'BUILD.json').read_text())
sha = hashlib.sha256((IMG/'BAG2CE_USA.bin').read_bytes()).hexdigest()
assert sha == b['BAG2CE_USA.bin'] and sha != prior, 'image not rebuilt'
print('BIN', sha, flush=True)
head = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
(HERE/'candidate_image.json').write_text(json.dumps(dict(bin_sha256=sha, source_commit=head), indent=2)+'\n')
fails = 0
def step(label, *args, log):
    global fails
    with (HERE/log).open('w') as f:
        rc = subprocess.run([sys.executable, *args], cwd=ROOT, stdout=f, stderr=subprocess.STDOUT).returncode
    tail = (HERE/log).read_text(errors='replace').splitlines()[-1:] or ['']
    print(label, 'exit', rc, tail[0][:100], flush=True)
    fails += rc != 0
F = 'notes/integration_widescreen_20261101/'
step('shades', F+'shades.py', log='shades.log')
step('guidance', F+'guidance_runtime.py', log='guidance.log')
for c in 'release1p release2p frida1p practice danceview pool debug challenger mirror'.split():
    step('select '+c, F+'select_runtime.py', c, log=f'select_{c}.log')
print('card unchanged', hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest() == card, flush=True)
print('FAILS', fails, flush=True)
sys.exit(1 if fails else 0)
