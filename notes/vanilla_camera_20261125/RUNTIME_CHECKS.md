# Runtime checks for the retail camera map (to run on a cold-booted, untouched USA disc)

Goal: log every shot change with emulator frame, triggering event and shot id on **Shorty's stage (kind 5, entry
242)** and **Heat's stage (kind 0, entry 234)**, through intro, a solo, a both section with an attack if one occurs,
a stage event if one occurs, the result shot and Fever Time. Static basis: `STATIC_MAP.md`; addresses are retail.
Disc: `roms/Bust A Groove 2 (USA).bin` (MD5 a91343a9…1587), memory card as in the earlier retail runs. Exe
breakpoints are valid at any time; Game Flow breakpoints (8008F6C0..) while entry 4 is installed (all of a match);
stage-overlay breakpoints (801DB1B8..) only while that stage's overlay is installed (check `*8008A2C8` → byte 0 =
kind before arming them).

## 0. Per-frame record (read at 80013E18, the `Camera_BuildView` call; one row per frame)

| field | address | note |
|---|---|---|
| flow step | 8005E7BC (s32) | 0..9 |
| beat | 8005F7C0 (s16) | |
| section turn / beats left | 8005FB4A (u8) / 8005FB48 (s16) | |
| camera mode / track sub | 8005E520 / 8005E4B8 (s32) | 0 hold, 1 path, 2 track, 4 blend |
| path, time, step, scale | 8005E4A0, 8005E428, 8005E42C, 8005E49C (s16) | |
| offset + flags | 8005E438..8005E447 | flags 0x7E / 0x17E / 0xF0 / 0xFE / 0 |
| intro state | 8005E4CC | 0,1,2,3 |
| attack owner / hold | 8005E525 / 8005E44E | |
| pre-solo beat / flash beat | 8005E424 / 8005E45A (s16) | |
| stage event | 8005E3E8 (s8), 8005E3EC (end beat) | |
| rail path, lean | 8005E414, 8005E3C0 | |
| eye / target / angles / roll | 8005E538, 8005E4A8, 8005E530, 8005E560 | |
| distance / quarter | 8005E548 (s16), 8005E4C4 (u8) | expect 0 always / 0-1 |
| Shorty step / tunnel | 801E4365 (u8), 801E67D8 (s8) | Shorty only |

**Path pointer → shot id.** stage = `*8008A2C8`; count = `*(stage+0xA0)`; index = `*(stage+0xA4)`; slot = position of
`8005E4A0` in `index[0..count)`. Shared: `L = *8005E668`; count = `L[0]`, index = `L[1]`; shot id = 0x100 + position.
Expect count 28 on Heat, 18 on Shorty; shared count 0 until Fever.

## 1. Breakpoints (execute), with what to log and what to expect

| id | address | log | expected |
|---|---|---|---|
| C1 | 80013F00 (`Camera_InitMatch` → intro) | a0, a1, a2 | a0 = `index[0]`, a1 = 0xFFFFFC00, a2 = 0x80052020; shared count 0 |
| C2 | 8001467C if a0 != 0 (`Camera_PlayPath` start) | a0 → slot, a1, `*(a2)` 16 B, ra | ra 80014318 intro, 800144F0 stage slot, 8001451C shared slot |
| C3 | 80014328 (`Camera_PlaySlot`) | a0 = shot id, a1 = speed/ticks, a2 → offset, ra | ra = picker: 8001769C solo, 800156B0 result, 80015B98 Fever, 80015A70 / 80015A54 Fever finale, 80015E78 / 8001606C Fever mode 2, 80018194 stage event |
| C4 | 800166EC (`Camera_PlayPathWindow`) | a0 → slot, a2, a3, `[sp+0x10]`, ra | Shorty Fever only: a1 0x10, len 8, (slot,start) ∈ (4,2)(5,7)(6,7)(7,2)(8,2)(9,7)(10,3); ra 80015B80 |
| C5 | 80013694 (`Camera_StartDance` call) | beat, 8005FBDA, 8005FBCC, mode | either mode 0 (intro ended) or 8005FBDA ≥ 8005FBCC |
| C6 | 80014F54 if a0 != 0 (`Camera_Blend` start) | a0, `*a1`, `*a2`, ra | a0 = 0x1E, ra 80014574 (inside the wrapper 80014564, whose caller is 80016CEC → ra 80016CF4); mode 4 for 30 ticks (15 frames), then 0 |
| C7 | 800136C4 | eye, target | intro state 1 → 2; home pose = this pose |
| C8 | 8001452C (`Camera_StartTrack`) | a0, ra | a0 1: ra 80016C94 (hand-over), 80016EC4 / 80016EEC (section); a0 3: ra 80018244 / 8001827C (event) |
| C9 | 80016ED8 | — | resume of the rail at the first 0/both turn (intro state 2 → 3) |
| C10 | 80014B7C | v0..: `8005E414` after the store, deck `8005E468` (Shorty `8005E478`), `8004F64C` | rail slot ∈ 1..3, no slot reused before all three were dealt |
| C11 | 80013A94 (pre-solo arm) | beat, 8005FB48, 8005FB4A, 8005FC0D | **Heat only**; never on Shorty; 5 beats before the solo |
| C12 | 800160D4 (`Camera_RandomOrbitCut`) | a0, ra, beat | ra 80014D00: beat = arm beat + 2 (Heat only); ra 80017734 / 800177EC: Fever strobe (Heat, 1 in 4) |
| C13 | 80018584 (`ScreenFlash_Start`) | beat | arm beat + 1, only when 8005E45A was armed |
| C14 | 80013CAC (`Camera_StartSectionShot` call) | turn, prev turn 8005E41C, 8005FB48, prev 8005E420 | on every turn change (or same-side solo growth) before the last 3 beats |
| C15 | 80013C10 (`Camera_StartStageEventShot` call) | 8005FB46, 8005FBA8, 8005FBA1, 8005FBAA, 8005FBE6, 8005FC14 | Heat cue 0/1: type 2, len 0x400; cue 2: type 0, slot 27; Shorty cue 0/1/2: type 0, slot 15/16/17, len 0x800/0x800/0x400, FC14 = 1 only for cue 1 |
| C16 | 8001841C / 80018434 (`Camera_EndStageEvent`) | beat, owner, 8005E3E9, 8005E3EA | next C14 the same frame (8005E41C = 0xFF); Shorty: eye = 8005E3C8 afterwards |
| C17 | 80013778 path: 800137A4 / 800137BC / 8001380C (owner set) | 8005FC44, 8005FC76, 8005E44E | owner 3 / 1 / 2, hold 0 / 30 / 30 |
| C18 | 80016428 (attack over) | 8005FC36, 8005FC68 | both 0 |
| C19 | 80013CD8 (`Camera_StartResultShot` call) | 8005FB89, frame | the frame after Game Flow 8009CF18 (8005FBCA := 1) |
| C20 | 800156B8 | — | draw only (`g_MatchWinner` 3): reset to home view |
| C21 | Game Flow 80098F90 | 8005E520 | step 5 waits here until 0 (result path done); then step 6/8/9 at 80099008 |
| C22 | Game Flow 800990C8, exe 800316D0 (after the count store in the delay slot at 800316C8) | `L[0]` before/after | shared count grows by the Fever package's path count (character 0: mode 1 → 9, mode 2 → 22) |
| C23 | Game Flow 80099168 | beat, 8005FBCC | 8005FC81 := 1; next frame `Camera_FeverShots` init (8005E418 still 0) |
| C24 | 80015B78 / 80015B90 (Fever shot) | beat, a0 | beat & 7 == 1 and beat > Fever intro beats; shot ids ordinary 0x101..0x106 never twice in a row; Shorty via C4 |
| C25 | 80015A4C / 80015A68 (Fever finale) | beat | beat ≥ 0x20: ordinary 0x100, Shorty 0x107 or 0x108 |
| C26 | Shorty overlay 801DB5B8 / 801DB638 | frame, beat, current shot id | tunnel on / off; no camera global changes except 8005E4C4 (and 8005E6B4) |
| C27 | Heat overlay 801DF8FC / 801DF90C, 801DF8C4..801DF8F0 | frame, beat | Heat's 8005E4C4 / 801E71A0 / 801E71A1 writes; then check C3 solo ids against the narrowed pool |

**Watches (write):** 8005E520 (every mode change = cut/blend boundary), 8005E4A0, 8005E4CC, 8005E525, 8005E3E8,
8005E414, 8005E424, and **8005E548** (expected: one write at 80013EA4 per match, nothing else).

## 2. Expected event order

### Shorty (kind 5)
1. C1 → C2 (ra 80014318): slot 0, 150 keys at ¼ key/tick (mode 1, ~300 frames at 30 fps). 8005E49C 0x100.
2. C5 → C8 (sub 1, ra 80016C94) → C6 (30 ticks) → C7. Check that eye/target were converted to rig-local first
   (eye changes at 80016C14 without a visual jump, because `Camera_BuildView` now composes the rig).
3. First turn change C14: turn 3 → C9 (mode 2); turn 1/2 → C3 solo (ra 8001769C), id 4..10, offset flags 0x7E
   (P1) / 0x17E (P2), a1 = 8- or 16-beat tick count. **No C11/C12/C13 on Shorty.**
4. Each later both section: C14 → C8 (ra 80016EC4) → C10 rail 1..3 (deck 8005E478). Watch 8005E3C0 move toward
   one of 0, ±0x3E8, ±0x7D0, ±0xBB8, ±0xFA0 as the score gap changes.
5. Attack (if any, both section): C17, then C18; no C3.
6. Stage event (if any): C15 (slot 15/16/17), C16 after 8/8/4 beats; for slot 15 8005FBE0.. tracks object 801E4AB4.
7. Tunnel: C26 on/off; record which shot is running (expected: whatever was picked, e.g. a P2 solo near beat 90).
8. Song end: Game Flow 8009CF18 → C19 → C3 (ra 800156B0) id 13/14 (flags 0xF0) or 11/12 (flags 0xFE), speed −0x400,
   60 keys → mode 0 after ~120 frames → C21 releases.
9. Fever (if P1 or P2 wins into Fever): C22, C23, then every 8 beats C4 with the windows above; at beat ≥ 32 C25
   (0x107/0x108).

### Heat (kind 0)
1. C1/C2: slot 0 (150 keys). 2. Hand-over as Shorty, without the rig conversion.
3. Before each solo: C11 at the beat with 5 beats left; C12 two beats later (ra 80014D00, a0 = next soloist side);
   half the time C13 one beat after C11; at the turn change the pre-solo pose is restored (800138D8) and C3 plays.
4. Solo C3: id 15..20 when the section has < 9 beats left, else 4..14 but **never 9** (and never 6/11 while
   801E71A0 = 1); 8005E49C = 8004F324[id] (table below).
5. Both sections: as Shorty, deck `8005E468`; third rail may be mirrored (`8004F41A` = 1, only when intro state 3).
6. Stage event: cue 0/1 → C8 (sub 3, ra 80018244) orbit, eye easing toward home + (0,0,0x4B0); cue 2 → C3 id 27
   (scale 0x100: 27 is outside the 27-entry table). End: no snap; rail restarts from the event pose.
7. Results: C3 id 24..26 (winner, flags 0xFE ± 0x100) or 21..23; 8005E528 from the pose table (8004F41C).
8. Fever mode 1: C3 ids 0x101..0x106 with 8005E49C = 8004F3CC[id − 0x100]; 1 Fever in 4 (`8004F53C` = 1): C12
   bursts (ra 80017734/800177EC) on beat 32; finale C25 id 0x100.

Heat scale table 8004F324 (slot: scale): 0-3 0x100, 4 0x19C, 5 0x1CC, 6 0x1BD, 7 0x13D, 8 0x13D, 9 0x140, 10 0x11E,
11 0x1AB, 12 0x13D, 13 0x16E, 14 0x14F, 15 0x15E, 16 0x1AE, 17 0x20F, 18 0x20F, 19 0x1DE, 20 0x1EE, 21 0x13D,
22 0x13D, 23 0x19C, 24 0x180, 25 0x18C, 26 0x1C0. Fever mode 1 (8004F3CC, shared 0x100..0x106): 0xFA, 0x1AB, 0x17A,
0x13A, 0xEB, 0x14F, 0xEB.

## 3. Pass criteria

- Every C3/C4 shot id falls in the pools of STATIC_MAP section 2 for that stage and phase; every mode-1 start is a
  cut (pose at the start frame = key 0 of the new path, after scale and offset), mode-4 only at the hand-over (and
  practice/Dance View).
- 8005E548 is 0 in all frames on both stages (confirms the tunnel's 8005E4C4 has no effect).
- The result shot always finishes before Game Flow leaves step 5 (C21).
- Shared count is 0 before C22 and equals the package's path count after it.
- Record every forced value (e.g. a score poke at 8005FBE8 to obtain Fever) in the evidence, as previous runs did.

## 4. Open questions these checks answer (STATIC_MAP Unresolved)

1 (cue timing: C15 frames/beats on both stages), 2 (actor +7 at C19: read `*(*(80060E30+8w)+7)` for both sides),
5 (8005FBF6 at C13), 6 (C8 with a0 = 2 ever?), 7 (8005FB4A during the intro at C5), 9 (beat-tick units: compare
C3's a1 with the beats elapsed until the next C3).
