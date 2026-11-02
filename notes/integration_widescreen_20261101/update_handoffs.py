"""One-time edits to the two earlier handoffs, keeping each file's line endings."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CRLF, LF = bytes((13, 10)).decode(), chr(10)

p = ROOT/'notes/widescreen_20261101/HANDOFF.md'
s = p.read_bytes().decode('utf-8')
i = s.index('## Known limitations / not done')
new = LF.join([
    '## Continued and integrated, 2026-11-01 (second client)',
    '',
    'The first client stopped at its session limit with the fade fix built but unverified. The feature is now merged, imported into',
    'canonical Studio and in the combined candidate. Results and evidence: `notes/integration_widescreen_20261101/HANDOFF.md`.',
    'The "test base" section above no longer applies: the mirrored timing files were not committed.',
    '',
    'Checked since the first client stopped, on the candidate: menu row, ending TV-off effect, Practice, 2P VS, Gas-O VS, command bar,',
    "Bi-O's panorama, frame time on Comet's stage, and SAVE DATA in both directions.",
    '',
    '## Known limitations',
    '',
    '- **FMV** (intro movie, possibly endings) stays stretched: the movie player uses its own 24-bit',
    '  display mode, and no dot clock gives an exact 4:3 window for it.',
    '- An old version-1/2 save loses bit 7 if Controller Remap saves before any rival-pool save, because',
    '  `remapping.c` rewrites +0x91 = 2. Version-3 saves (the CE card) keep it. Not re-tested.',
    '- No hardware test. GPU time was not measured.',
    '',
])
if CRLF in s:
    new = new.replace(LF, CRLF)
p.write_bytes((s[:i] + new).encode('utf-8'))

p = ROOT/'notes/integration_flash_20261101/HANDOFF.md'
s = p.read_bytes().decode('utf-8')
a = '**`BAG2_build/candidate` is NOT rebuilt.** It is still `afc7c150...` from 576c0a2, which has the older fill that stays lit.'
assert a in s
p.write_bytes(s.replace(a, 'Update: candidate has since been rebuilt with this behaviour; see `notes/integration_widescreen_20261101/HANDOFF.md`. The test image below remains the record for this step.').encode('utf-8'))
print('handoffs updated')
