"""Cold-boot a disc with the save block relink and compare g_Save with the card's record.

The card is loaded at boot. The struct in RAM must equal the card record converted by
tools/save_block.py (old layout: fields from +0x31 up by 0x10, version byte set), apart from the
loaded flag (+0x90). Reads only; the card file is not written by this script.

    python notes/native_ids/save_block_runtime.py CUE [--card PATH] [--tag NAME]
"""
import argparse, json, struct, sys, time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R, save_block as SB

OUT = Path(__file__).resolve().parent


def card_record(card):
    """The first valid 0x100-byte record of the BAG2 save (checksum: xor of 63 words at +0xFC)."""
    d = card.read_bytes()
    i = d.find(b'BUST_A_GROOVE_2\0')
    while i >= 0:
        rec = d[i:i + 0x100]
        words = struct.unpack('<64I', rec)
        x = 0
        for w in words[:63]:
            x ^= w
        if x == words[63]:
            return rec
        i = d.find(b'BUST_A_GROOVE_2\0', i + 1)
    raise SystemExit('no valid record on the card')


def expected(rec):
    """SaveBlock_LoadRecord in Python."""
    if rec[SB.VERSION_AT]:
        return bytes(rec[:SB.NEW_SIZE])
    out = bytearray(SB.NEW_SIZE)
    for i in range(SB.NEW_SIZE):
        if i < SB.SPLIT:
            out[i] = rec[i]
        elif i >= SB.SPLIT + SB.GROW:
            out[i] = rec[i - SB.GROW]
    out[SB.VERSION_AT] = SB.VERSION
    return bytes(out)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('cue'); p.add_argument('--tag', default='save_block_boot')
    p.add_argument('--card', default=str(ROOT / 'BAG2_build/memorycards/BAG2CE.mcd'))
    a = p.parse_args()
    exe = (Path(a.cue).parent / 'files/SLUS_011.59').read_bytes()
    at = R.linked(0x8004F650, exe)
    rec = card_record(Path(a.card))
    want = expected(rec)
    with NativeMCP(timeout=120) as c:
        def call(n, **k):
            r = c.call(n, k)
            if r.get('isError'):
                raise RuntimeError(r)
            t = r['content'][0].get('text', '')
            try:
                return json.loads(t)
            except Exception:
                return t
        if call('get_status').get('state') != 'shutdown':
            call('shutdown_system', save_resume_state=False)
        call('boot_game', path=str(Path(a.cue).resolve()), fast_boot=True)
        time.sleep(20)
        got = bytes.fromhex(call('read_memory', address=hex(at), size=SB.NEW_SIZE)['data'])
        shot = OUT / f'{a.tag}.png'
        call('take_screenshot', path=str(shot))
    diff = [i for i in range(SB.NEW_SIZE) if got[i] != want[i] and i != 0x90]
    rep = dict(cue=a.cue, g_save=f'{at:08X}', record_version=rec[SB.VERSION_AT], loaded_flag=got[0x90],
               version=got[SB.VERSION_AT], differences=[f'+{i:02X}: {got[i]:02X} want {want[i]:02X}' for i in diff],
               ram=got.hex(' '), screenshot=shot.name, ok=not diff)
    (OUT / f'{a.tag}.json').write_text(json.dumps(rep, indent=2) + '\n')
    print(json.dumps({k: v for k, v in rep.items() if k != 'ram'}))
    print(rep['ram'])


if __name__ == '__main__':
    main()
