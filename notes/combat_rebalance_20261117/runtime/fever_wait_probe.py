"""Chart end -> Fever Time on a stage (NEW CE 2026-11-27, user: "First groove stages hang for too long when waiting for a
fever time"; match_flow.c SONG_TAIL fade on ported stages).

Cold boot of the harness disc, VERSUS P1 v P2 (select objects), both CPU 100, on stage id STAGE: the stage select's ring
(Character Select StageRing_StageIds 800960F8, read live) gives the slot. Near the song's end P1's score is set to
60,000 (FORCED, recorded) so the result is a Fever Time. From the chart's last beat (flow step 4) every 0.25 s: flow
step / sub-step, XA track and clock, Fever mode, both dancers' clip status. Reports the seconds from step 4 to the song
stop (track -1), to step 6 (Fever load) and to the Fever theme (track 22).

    python fever_wait_probe.py STAGE [P1 P2]
Writes fever_wait_<stage>.json beside this file.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
sys.path.insert(0, str(HERE.parent / 'harness'))
import harness

STAGE = int(sys.argv[1])
P1, P2 = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (0, 7)
out = dict(disc=T.ENV['disc'], stage=STAGE, p1=P1, p2=P2, forced='P1 score 60000 near the end', log=[])


class Game(harness.Game):
    def prepare_stage(self, p1, p2, stage):
        self.boot()
        self.tap('Down'); self.tap('Cross', wait=1)
        deadline = time.monotonic() + 20
        while self.val(0x8005E7B4) != 13:
            if time.monotonic() > deadline:
                raise RuntimeError('VS select timeout')
            time.sleep(.1)
        time.sleep(.5)
        self.choose(p1, 0); self.tap('Right', slot=1); self.choose(p2, 1)
        for side in (0, 1):
            self.tap('Cross', slot=side, wait=.5)
            self.tap('Cross', slot=side, wait=.6)
        time.sleep(1)
        ring = list(self.raw(0x800960F8, 32))
        slot = ring.index(stage)
        out['ring'] = ring[:28]
        for _ in range(40):
            if self.val(0x80096F56, 1) == slot:
                break
            self.tap('Right')
        assert self.val(0x80096F56, 1) == slot, ('slot', slot, self.val(0x80096F56, 1))
        self.call('press_button', button='Cross', slot=0, duration_frames=3)


try:
    with Game() as g:
        g.prepare_stage(P1, P2, STAGE)
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    out['stage_loaded'] = drv.rt(drv.read(0x8008A2C8, 4), 1)[0] if False else None
    total = drv.read(0x8005FCA2, 2)
    while drv.read(0x8005F7C0, 2, True) < total - 6:
        time.sleep(.5)
    drv.write(0x8005FB7C, (60000).to_bytes(4, 'little'))          # g_Score[0]
    t4 = None
    t0 = time.monotonic()
    while time.monotonic() - t0 < 90:
        st = dict(t=round(time.monotonic() - t0, 2), step=drv.read(0x8005E7BC), sub=drv.read(0x8005E7C0),
                  track=drv.read(0x8008A350, 2, True), clock=drv.read(0x8008A354, 4, True), fever=drv.read(0x8005FBB0, 1),
                  stage_byte=drv.rt(drv.read(0x8008A2C8, 4), 1)[0], gfx_frames=int.from_bytes(drv.rt(0x801FC928, 4), 'little'),
                  tail=int.from_bytes(drv.rt(0x801FC958, 4), 'little', signed=True), predraw=hex(drv.read(0x80052F44, 4)), scene=drv.read(0x8008A308, 1))
        out['log'].append(st)
        if st['step'] >= 4 and t4 is None:
            t4 = st['t']
        if t4 is not None and st['track'] == 22:
            break
        time.sleep(.25)
    L = out['log']
    first = lambda f: next((s['t'] - t4 for s in L if s['t'] >= t4 and f(s)), None) if t4 is not None else None
    out['to_song_stop'] = first(lambda s: s['track'] == -1)
    out['to_step6'] = first(lambda s: s['step'] == 6)
    out['to_fever_theme'] = first(lambda s: s['track'] == 22)
    print('stage', STAGE, 'song stop', out['to_song_stop'], 'step 6', out['to_step6'], 'Fever theme', out['to_fever_theme'],
          flush=True)
finally:
    (HERE / f'fever_wait_{STAGE}.json').write_text(json.dumps(out, indent=1))
