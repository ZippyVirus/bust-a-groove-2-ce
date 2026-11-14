# BAG1 USA stage 11 (Robo-Z) — 1P boss vs VS behaviour

Source: `usa_exe.lst` (SCUS_942.63) and `../stage/usa_robo_stage.lst` (ST_ROBO DBI at 801E17B0).
Static read only, no runtime checks. **C** = Confirmed (read in the listing), **L** = Likely (inferred).

## Terms and predicates

| Name | Meaning |
|---|---|
| `S11` | `*(u8*)(*(u32*)800979D4) == 11` (stage id) |
| `GIANT(a)` | actor `a` has `+2 == 11 && +5 != 0` (CPU Robo-Z). ST_ROBO's own code uses `+5 == 1` |
| `BOSS` | `S11 && (GIANT(side0) \|\| GIANT(side1))` |
| `HUMAN(a)` | `+5 == 0` (no id test) |
| `MIRROR` | `GIANT(side0)`: the CPU Robo-Z is on side 0 (human is P2). Only side 0 is ever tested for this |
| type 3/4 | `80061560 - 3 < 2` (practice / dance view; the code treats 3 and 4 the same). The values 1 = 1P and 2 = VS come from the brief and were not checked here |
| id 10 | an actor with a partner object at `80069390[side*8+4]` (the focus point is the midpoint of the pair). **L**: Capoeira |

`80068704` bits: `>>2 & 3` = solo role (0 none, 1 side 0, 2 side 1) **L** (matches `notes/frida_port_research/test_camera_director.py`), `0x100` = attack camera, `0x200` = special timed sequence that uses beat table `800519AC` **L**: the fever/solo-time shots. `80068740/44` = side 0/1 score **L**.
Camera globals: eye `80061418`, target `80061398`, shot focus `80061360` (+0xC flags: bit 4 = negate X of eye and target, `&3` = 1/2 means add the focus offset; **C** 8001728C..800173A8).

## Exe sites (all comparisons with 11 found)

| Site | Function / role | Condition | Effect | 1P giant | VS (no giant) |
|---|---|---|---|---|---|
| 80015EC4 | 80015E24 `Clip_RootOffset(actor, clip, data, out, frame)`: root-node displacement of a clip frame (`+0x3B00..` halves >>1) | `S11 && HUMAN(actor)` | out xyz `>>3` (1/8) **C** | human: 1/8, giant: full | both 1/8 |
| (caller) 800315A8 | 80031574 root-motion: `+0x439C/+0x43A4` (root matrix X/Z) = pos − root offset | via the above | tiny dancers' root motion is scaled 1/8 **C** | — | — |
| 800174D8 | 800173D4 lean camera (mode 1, `800613A8 == 1`). Driven by score diff `t0 = [80068744] − [80068740]` | `BOSS` (side 0 or side 1) | clamp ±0x1000 (normally ±0x3000), smooth `80061324 += (t0 − old)/8`, place eye/target on the **stage spline** `stage+0x68 → [+4]` at index `(n−1)*(0x1000 ± v)/2 >> 12`, blending two neighbouring keys (8004A7CC). Normal stages use a sine arc **C** | spline camera | normal ±0x3000 arc |
| 80017B40 | same (spline section) | `GIANT(side0)` | use `−v` and negate eye.x/target.x (80017C70) **C** | mirrored if MIRROR | — |
| 800185D4 | 8001859C camera director, new-shot reset (`800613B0 == 0 && 80061408 == 0`) | `BOSS` → else `S11 && type 3/4` → else default | BOSS: eye/target = spline midpoint (`n/2`), X negated if MIRROR, blend over 0x1E. S11 and type 3/4: fixed eye (−0x754, 0x5D7, −0x1A5), target (−0xD, −0x20C, −0xD7D), X negated if `8006872A != 0`. Otherwise 8005198C/8005199C **C** | spline mid | default table (same as every stage) |
| 800189EC, 80018A44 | director: solo role 1 (side 0 dancing) | stage, `+5`, 80061408 | Focus = side 0. y = `+0x43DC` only if NOT (S11 && HUMAN). Shot: not S11 → global bank `80061548→4` `[+0x34 + rand%8*4]`; S11 && GIANT(side0) → `stage+0x68 [+0x08 + rand%5*4]`; S11 otherwise → `stage+0x68 [+0x1C + rand%5*4]`, flag 1 **C** | giant soloing: boss shots (+0x08); human soloing: +0x1C shots | +0x1C shots, no y override |
| 80018B2C, 80018B84 | director: solo role 2 (side 1) | same with side 1 | same; flag 5 (offset+mirror) for normal, flag 1 for the giant **C** | as above | as above |
| 80018DA0 | director, attack (`80068704 & 0x100`): attacker CPU, victim human → focus on the victim | S11 | skips the `+0x43DC` y override; shot is still from the global bank `[+0x0C + rand%3]` **C** | — | (path needs a CPU attacker) |
| 80018E58 | director, attack, other cases (focus attacker) | S11 | skips the y override, skips the per-character attack-clip targeting (ids 0/1/3/7/10 clips 0x4D..0x4F, 80015E24 offsets) and takes a plain random global `[+0 + rand%3]` shot, a1 = −0x800 **C** | same | same |
| 800192EC | director, 0x200 sequence, orbit shot (25 % chance, beat index 0x71..0x80) | S11 | orbit radius `0x1F4 + rand&0x1FF` (normal `0x3E8 + rand&0xFFF`) **C** | closer | closer |
| 80019468 | 0x200 sequence, first shot | S11 | no y override **C** | | |
| 80019524, 800195AC, 8001963C | 0x200 sequence shot pick (every 32 beats) | S11 | count 5 first / 4 later (normal 7/6); shots `stage+0x68 [+0x30 + i*4]` (normal global `[+0x18 + i*4]`); flag 5 if `80061318 != 0` **C** | stage shots | stage shots |
| 800197B4 | 80019774 intro camera init (eye 0,0x2F0,0xFA0 / target 0,0x2F0,0) | `S11 && (GIANT(side0) \|\| (type 3/4 && side0 id == 0xFF))` | shot `stage+0x68 [0]`, 300 frames, focus flag 4 = mirror X. Otherwise the same shot with zero focus 80054394 (all stages use `+0x68[0]` for the intro) **C** | mirrored only if MIRROR | unmirrored |
| 8001B464, 8001B49C | 8001B2F8 id-10 effect init (`actor+0x4444`, types 4..8) | `S11` and actor word0 & FFFF0000 = 000A0000 / 010A0000 (id 10, slot 0/1) | emitter X = x ∓ 0x20 (normal ∓ 0x100) **C** | | |
| 8001BA38/6C, 8001BDB8/EC, 8001C14C/80, 8001CA18/50 | id-10 effect updaters 8001B9F0, 8001BD70, 8001C104, 8001C9CC | same | same ∓0x20 vs ∓0x100 **C** | | |
| 8001CEA0, 8001CF88 | 8001CCB0 id-10 ring effect draw (16-segment fan) | `S11 && HUMAN(owner)` | OT slot `z*4 − 0x150` instead of `z*4 + 0x10` (0x58 slots nearer, drawn over the tiny dancer) **C** | | |
| 800303C8 | 80030090 set-motion: id-10 partner placement on clip 0x4D | S11 | partner X offset ±0x200 `>>3` **C** | | |
| 80030244 (extra) | 80030090 set-motion, requested motion 0x69 | `GIANT(actor)` on **any stage** | play clip 0x54 and set `+0x43A0 = 0` **C** | giant rises **L** | n/a |
| 800307E4, 80030824 | 800307AC placement | `S11`; `GIANT` → origin, divisor 1. Else node-12 point (`stage+0xC→+0xCDC→+4`, `[slot&1]`, `*3*512>>12`), id 10 X+0x20, slot 2 X−0x50, slot 3 X+0x50, no id-based Y offsets, divisor 8 | scale `800558FC[id]/8`, `+0x34` field /8 **C** | giant + tiny human | both tiny |
| 80030A54 (extra) | placement tail | `GIANT(actor)`, any stage | `+0x43A0 = 0x1000` **C** | — | — |
| 80031470 | 80031040 actor draw, second pass 8002E268 (node `+0x100→+0xEC`, needs eye.y `8006141C > 0`) | stage 1: never. S11: only `GIANT`. Other stages: always | **L**: floor reflection/shadow | only the giant | nobody |
| 80031AE4 | 800318D0 clip sound events | compares with **1** (s7 = 1), not 11 | stage-1 SFX remap (0x1505.. → 0x4100..0x4102) **C** | — | — |
| 80037BE8, 80037CB4 | 800379D8 stage draw (back colour stage+0x60, DRAW handler 80056D7C[id], node culling) | S11 | OT base `800774E4 += 0x90` around the stage-node draw, restored after (stage geometry sorted 0x24 slots deeper) **C** | yes | yes |

`+0x43A0` is the Y translation of the actor root matrix at `+0x4388` (80032180..94 writes x/y to `+0x439C/+0x43A0`) **C**. So the CPU Robo-Z starts with Y = +0x1000 (PSX +Y is down, so he is below the floor) and is reset to 0 when motion 0x69 starts **L**. Motion 0x69 (and 0x6A before it) is issued by 8002445C, the timed pre-song/end sequence keyed on `80097A68` against `80068458` **C**; which phase it is was not determined.
The `stage+0x68` camera table is generic. Every stage's intro reads `[0]`; only stage 11 reads `[+4]` spline, `[+0x08..+0x18]` boss shots, `[+0x1C..+0x2C]` dancer shots and `[+0x30..+0x40]` 0x200-sequence shots **C**. **L**: set by the stage loader (8002986C).

## ST_ROBO overlay (801E17B0)

Header `801E17B4[5]` = object-type jump table (used at 801E3184); `801E17CC[7]` = floor-tile UV rotation table (801E49A4) **C**.

**INIT 801E5870** **C**
- Preset choice: in type 3/4 → `8006872A != 0`; otherwise → `side0 +5 != 0` (any CPU on side 0, no id test). B if true, else A.
- `8002ACA0(colours[3], matrices[3 x 0x20], 9 x 8 bytes)` → 80069318 / 80069298 / 80069250, then 8002A2B8.
  - A (801E5974): colours 5C6858, 989090, 8A8484; matrices 801E5980, 801E59A0, 801E59C0; third block 801E59E0.
  - B (801E5A28): colours 5C6858, 8A8484, 989090; matrices 801E5A34 (= A's first), 801E5A54 (= A's third), 801E5A74 (= A's second); third block identical.
  - So B = A with light sets 1 and 2 swapped (**L**: the side-0 and side-1 dancer lights), so the lighting follows the camera mirror. 1P with human P1 and VS → A; 1P with human P2 → B.
- 801E4854: builds a 19x19 textured floor-tile grid (two buffers) from map 801E5BB0. It resets the texture-animation caches 801E5E7C/801E5E8C (0xFF) and the flash 801E5E98 = 0, then calls 801E1DD4 (spawner reset: 12 objects at 801E5EAC, stride 0x48, model node index from 801E5AF4; 128 particles at 801E620C, stride 0x1C; volumes 801E7016 = 0x32, 801E701A = 0x50; 801E7012 = 0).

**Per-frame (DRAW 801E4C84 → 801E1EB4 → 801E2914 update)** **C**
- 801E17E8: VRAM texture animation from `800774DC`; floor draw relative to the camera.
- Volume ramps on `80068704` bit 0 then bit 0x40: 801E7016 0x32→0x1E, 801E701A 0x50→0x32.
- Spawner state 801E7010:
  - 0: spawn type 0 every 40..59 frames (801E2D70(0, rand4)) until `80068714 > 0`.
  - 1: wait until all 12 slots are free.
  - 2: keep 8 settled type-1 objects; when `80068714 >= 2`, set 801E7012 = 1.
  - 3: spawn type 2 every 20..49 frames.
  - **L**: `80068714` = song phase.
- Object updater 801E3000(i). It first finds the giant (side 0, then side 1, `+2 == 11 && +5 == 1`). `s1` = XZ distance from the giant to the object, `s0` = giant `+0x43A0`; with no giant both are 0x7FFFFFFF. It then switches on type `+2` (sub-state `+3`):
  - **Type 0** (801E318C, walkers): at radius < 0x600, if `s0 < 0x20` (giant risen) the walker takes a random heading, walks, plays a 801E5BA4 sound and wanders. Otherwise it goes to state 3: keeps walking and is freed beyond 0x1400.
  - **Type 1** (801E364C, idlers): triggers when `min(dist to origin, s1) < 0x800`: spin ±0x20, sound, knocks objects within 0x100. In state 3, if 801E7012 is set and `s1 < 0x300`, it becomes type 3/4.
  - **Type 2** (801E3AE0, runners): `s1 < 0x300` → becomes type 3/4 with sound 0x14. Otherwise any other active non-3/4 object within 0x180 → both become 3/4. Freed past 0x1400.
  - **Types 3/4** (801E4010/801E41A0, destruction): 4 debris particles (801E43E4), flash 801E5E98 = 0x2000. Type 3 tumbles with gravity and bounces; type 4 blinks for 0x14 frames, then the slot is freed.
  - Tail: writes the object matrix into stage node `+6` (`stage+0xC + n*0x100`, `+0xF0` visible) and `stage+0x14 + n*0x20` **C**.
- Flash (801E54EC): `t = min(801E5E98, 0x1000)`, decays 128/frame. The flash light is blended into the actors' light colour matrix `+0x4420..0x4431` and back colour `+0x4440`:
  - `X = side (+5 of side0 != 0)` (the human side in 1P; side 0 in VS) and its partner object: column 2 only → 801E5E5C.
  - The other side (the giant in 1P; side 1 in VS): back colour → A0,78,78 (801E5E58) and all three columns → 801E5E64/6C/74.

ST_ROBO tests of `+5` / id 11 / game type: 801E3034..801E30C8 (giant search), 801E5540 (flash side), 801E5874/801E5898/801E58CC (INIT preset). Nothing else **C**.

## 1P vs VS summary

| Feature | 1P (CPU Robo-Z) | VS / no CPU Robo-Z |
|---|---|---|
| Placement / scale | giant at origin, full scale, root Y +0x1000 until motion 0x69 (→ clip 0x54, Y 0) | both dancers on node-12 points at 1/8 |
| Root motion | human 1/8, giant full | all 1/8 (HUMAN test) |
| Camera | spline (`stage+0x68[4]`) lean camera clamped ±0x1000, boss shot list +0x08 when the giant solos, mirrored if the giant is side 0 | normal lean arc ±0x3000, default reset camera; stage shot lists +0x1C / +0x30 still used |
| Intro | `+0x68[0]` mirrored if the giant is side 0 | `+0x68[0]` |
| Lighting | preset B if the giant is side 0, else A | A (B only when side 0 is a CPU) |
| Crowd | walkers wander after he rises; idlers/runners explode near him | walkers leave; no giant-triggered explosions; runner collisions still explode and flash |
| Reflection pass | giant only | none |
| Stage-wide | OT +0x90 stage sort, closer orbit, no `+0x43DC` y offsets, id-10 effects ∓0x20 | same |
