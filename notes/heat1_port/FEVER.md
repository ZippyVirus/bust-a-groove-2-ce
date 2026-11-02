# BAG1 Fever Time, win and lose cameras on ported stages (2026-11-02)

User requests: every ported stage uses BAG1's Fever Time theme and BAG1's Fever, win and lose cameras;
the native shots looked too zoomed in there. Labels: **Confirmed** (read in the bytes or run), **Likely**.

## How BAG1 does it (Confirmed, BAG1 USA SCUS_942.63)

- Entry: per-side state machine at 8001FF60 / 80024xxx: a winner over 49999 points sets flow flag 0x200
  (80068704) and clears 0x100.
- Music: `Xa_Play(14)` at 800201F4 and 80024E34: file index 1, channel 6 = `XA/DANCEXA2.XA` channel 6,
  676 audio sectors, 36.05 s. USA and JPN hold the same bytes (hash 9cbcdbd1fec6).
- Dance: 113 frames into the track, state 160 + (rand & 1), state table 8005589C maps 160/161 to clips
  82/83, the 32-beat routines every port already uses. On clip end `Xa_RequestFade(0x50)`.
- Timing: table 800519AC, 129 quarter-beat times, 113..1008. So 32 beats over 895 frames. BAG2's chart 12
  (8004F274) has the same shape at 98 / 778, one both-dance section of 32 beats.
- Cameras: the director's two event handlers, flags in 80068704:
  - 80018CB4, flag 0x100: win and lose. Winner side from the per-side record bit 0x200 (80068758 +6 /
    +0x1A). Frames the winner (BAG2's Camera_StartResultShot descends from this); a common shot at random.
  - 800190E0, flag 0x200: Fever. Every 32 quarter-beats, one of seven common paths (+6, never the same
    twice); 1 in 4 Fevers cuts to random close-ups for the last quarter-beats.

## What CE does

| Piece | Where |
|---|---|
| Song | XA track 22, BUST2_03 channel 6, a filler copy (`tools/bag1_fever.py install_xa`, ce_build replaces the file). Length 37 s, level 200 (native Fever 160, BAG1's measures 2.05 dB lower) |
| Track and chart | A stub on `Xa_Play` in the vacated CharOverlay_HandlerB slot 80052D78 (`bag1_fever.install`, final link). FeverTime_Begin stays retail |
| Which stage | 80013E18 is not `jal Camera_BuildMatrix`: every ported stage installs its own camera there |
| Cameras | `tools/frida_camera.py` keeps both handlers; `camera.c Bag1Camera_Event` sets the flags, clock, record bits and winner side, then runs the director. The native shot still runs underneath: the result flow waits on its length |
| Frida, Hamm | Frozen Studio baselines (`frozen=True` builds them as they were); `tools/bag1_event_camera.py` adds the handlers as guarded Studio edits. Hamm's camera C holds their range, so his go to 801E8B58, the dead camera copy at the end of his package |

Removed from the handlers: three lines holding BAG1's side animation records (800693A8, no BAG2 twin), and
the Fever close-up's hand-node target (BAG1's 0x100 node stride; BAG2's is 0xB0): all three targets are the
body one now. **Likely** close to BAG1; not compared side by side with a BAG1 run.

## Pitfalls found

- **Zero on disc is not free.** The first hooks went in Main 8003898C, zero in the file, and crashed on the
  first Fever: `ending_xa_tables.patch` emptied that routine for the XA position table the game fills at
  boot (jump to address 1, caught with a breakpoint on the exception vector, filtering interrupts by
  COP0 Cause). Compare a RAM dump from a running match before calling a range free. Guard:
  `test_stub_slot_is_a_vacated_table`.
- **Hamm's per-frame call regressed in the Heat port's first version.** `added_stages.entry_calls` read
  `hamm_stage.build()`, the frozen baseline, whose camera copy at the end of the package is dead; the list
  entry then called it instead of the installed wrapper 801DB7B8 and skipped the shared camera C. Now
  `hamm_call()` reads the installed slot table. Guard: `test_every_added_stage_calls_its_live_camera`.
  Never committed.
- The relink follows temporaries into hooks: a hook reached with a global's lui in v1 fails with
  `escape:cmp` unless it writes v1 first. Moot with the stub, kept here for the next hook.
- `patch_bytes` with `disassemble: false` over existing instructions fails with "Memory change conflicts".

## Evidence

Runtime results: `runtime/fever/*.json`, sheets `runtime/fever/sheet_*.png`, harness `runtime/fever_matrix.py`
(Debug Stage Select, P1 CPU 80, P1's score written to 60000 two beats from the end so every run reaches Fever).
