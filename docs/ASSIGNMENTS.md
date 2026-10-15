# ASSIGNMENTS.md: your work, in one place

This is the single list of things for **you** to do. Other files link here instead of keeping their own lists.

**Status:** `Open` (not started) → `Attempted` (you've sent me your answer) → `Reviewed` (we went over it; result logged below).
Only work you did yourself counts. Anything I answered for you is marked *Demonstrated* and doesn't count.

**Learning** assignments build your skills. **Chores** are quick jobs only you can do (they need your machine, your ears or your eyes); they help the project but aren't practice.

---

## Where you are (by skill)
Stages from the project instructions: 1 Demonstration · 2 Guided practice · 3 Independent · 4 Collaboration.
I move a skill up only after a reviewed assignment shows you've got it.

| Skill | Stage | Evidence |
|---|---|---|
| Reading little-endian hex | 2 | worked through the exe header with me |
| Building addresses (`lui` + `addiu`) | 2 | worked example in STUDY_GUIDE.md |
| Ghidra navigation (G, D, L) | 2 | imported and disassembled the exe yourself |
| Following XREFs | 1 | not practised yet |
| Reading loops in assembly | 1 | BSS loop was demonstrated, not done by you |
| File formats / archives | 1 | all of it done by me overnight |
| Bit fields (`srl` + `andi`) | 1 | only seen in LEARNING.md |
| Dynamic analysis (DuckStation debugger) | 1 | first breakpoint set and read 2026-10-14 (guided), saw load delay slot live |
| 3D basics (meshes, skeletons, projection) | 1 (Track R started) | opened models in Blender and an online viewer; spotted 4 real export bugs by eye (2026-10-12) |
| Animation (keys, deltas, rotation order) | 0 | not started; demonstrated 2026-10-12 (LEARNING.md §9) |

---

## Learning assignments (suggested order)

### A1. Read the whole XA pointer table · `Open` · Ghidra · ~10 min
The table at `0x80056B78` holds 4 pointers (4 bytes each). The first one is worked out in STUDY_GUIDE.md, so this goes further.
1. In Ghidra, read the bytes of all 4 entries (`80056B78`, `...7C`, `...80`, `...84`) and convert each to an address yourself before checking.
2. Go to each address. Which filename is at each one?
3. The strings live between `80010E00` and `80010E3C`. Are they stored in the same order as the table, or not? Why might that be?
4. Bonus: press **P** on each entry so Ghidra shows them as pointers.

### A2. Session 2: from the XA table to "which song plays" · `Open` · Ghidra · one session
Follow **SESSION_2_PLAN.md**: warm-up, Exercises 1, 2, 3, 3b, 4. Check yourself against ANSWER_KEY_SESSION_2.md only after each one.
Practises: `lui`/`addiu` with a negative number, XREFs, reading a real function, the length table.

### A3. Read the BUST2.BIN header by hand · `Open` · hex editor (e.g. HxD) · ~15 min
Open `extracted\USA\BUST2.BIN`. Using the layout in RESEARCH.md (magic, count, then `(offset, size)` pairs):
1. Read the magic and the entry count.
2. Read entry 0's offset and size, then entry 1's.
3. **Predict** entry 1's offset from entry 0's (end of entry 0, rounded up to a multiple of `0x800`). Then check your prediction against the table.
4. Explain in one sentence why the game wants every entry to start on a `0x800` boundary.

Practises: little-endian, alignment, reading a table of contents.

### A4. Read a bone table by hand · `Open` · paper or hex editor · ~10 min
The first model block (#123/0) starts:
`2A 00 00 00 | FF FF FF FF FF FF FF FF 01 00 00 00 17 00 00 00 | 00 00 00 00 02 00 00 00 0A 00 00 00 FF FF FF FF`
Layout: a node count, then 4 signed numbers per node: (parent, next sibling, first child, next root). `FF FF FF FF` = -1 = none.
1. How many nodes?
2. Node 0: which of its four fields are "none"? What is its next root?
3. Node 1: its parent, next sibling and first child.
4. Sketch the start of the tree.

### A5. Bit fields in a polygon word · `Open` · paper · ~10 min
*Invented example, not from the game.* A quad's first word is `0x2D1E0F05`. Each vertex index is one byte: bits 0-7, 8-15, 16-23, 24-31.
1. Write out the four vertex indices (in decimal).
2. The game does `srl t5,t4,0x6` then `andi t5,t5,0x3fc` on this word. What value ends up in `t5`, and why is it 4 × one of your indices?
3. Write the two instructions that would do the same for bits 16-23.

### A6. Session 3: watching the game run · `Open` · DuckStation · one session
Follow **SESSION_3_PLAN.md** after A2: memory view, your first breakpoint, and changing `a0` live to try forcing a Japanese theme.

### A7. First look inside a 3D model · `Open` · Blender · ~30 min
Uses our export `BAG2_decoded\models\characters\bag2_127_0.glb` (File > Import > glTF 2.0). Also covers chore C3: note anything that looks wrong.
1. Orbit around the model. Switch the viewport to **wireframe**. Roughly how many triangles make up a forearm? (This is what "low poly" means.)
2. Select the skeleton (armature) and switch to **Pose Mode**. Rotate the upper-arm bone. What moves, and what doesn't?
3. Before step 2, **predict**: if you rotate the hip bone instead, what moves? Then test it.
4. In the Image Editor, open one of the model's textures. Can you match a region of the image to a body part?

Practises: mesh vs. skeleton, parent/child transforms, textures and UVs.

### A8. Decode three animation keys by hand · `Open` · paper · ~15 min
*Invented bytes, using the real rules (MODEL_FORMAT.md → Animation).* A bone stream starts `0C 00 | F0 0F | 7A 78 F0 40 75 …`
(header: u16 size, s16 start value, little-endian; then one code per key: `byte − 0x78`, or `0xF?` + next byte = a 12-bit signed delta).
1. What is the start value? Is it close to 0° or 360° (4096)?
2. Decode the next three keys (running value after each delta).
3. Which code took two bytes, and why does the format need that escape at all?

Practises: little-endian, signed numbers, delta encoding.

### A10. Which stage is Kelly's, which is Pander's? · `Attempted` (step 1) · Ghidra + contact sheet · ~20 min
Started 2026-10-14 (thread "stage textures for Pander and Kelly"). Stages have no names, only numbers 0-12; the exe
table at USA `0x80056958` turns a stage number into a BUST2.BIN entry. Check yourself against ANSWER_KEY_STAGES.md after.
1. How wide is each value? (Answered 2026-10-14: 2 bytes. Correct. Follow-up mix-up: thought the table runs 231..245
   in order; it doesn't, it's 13 slots in stage order, and Ghidra shows the bytes in hex, little-endian.)
   2026-10-14: asked for refreshers on endianness, address vs contents, and `0x` notation. Re-explained;
   reinforce "Reading little-endian hex" before moving it up. Check question posed: `F3 00` at `8005695A` (= 0xF3 = 243).
   Answered 243 correctly (own work). Missed that the `00` sits in the next byte (Ghidra shows undefined data one
   byte per row); explained. Now on step 2.
   Asked how we know it's a 2-byte value. Answer: the reading code (`sll ..,1` + `lhu` at `0x800341b8`-`0x800341c0`).
   2026-10-14: walked through registers (v0/v1/a0), lui/lbu/addiu/sll/addu/lhu/jal/j, delay slot, Ghidra `=>`.
   2026-10-14: step 2 done (own work): typed 80056958 as dw[13], renamed StageTable (and FUN_80033324 SceneLoader).
   Data Convert: use Data > Settings > Format (Convert only works on instruction operands).
   Posed next: the ee/ef/f0 list at 80056974 (predict entries, compare contact sheet, link to a table slot).
   Posed: why multiply the stage number by 2? Also taught: Ghidra word = 2 bytes, dword = 4; MIPS halfword = 2, word = 4.
2. In Ghidra, go to `80056958`, put the cursor there, press **T**, type `word` (2-byte value), then **[** to make an
   array of 13. Right-click a value > Convert > Unsigned Decimal. Write down stage number -> entry for all 13.
3. Look past the 13: what extra numbers follow, and what might they be for?
4. Match the entries to the stages you recognise in `BAG2_decoded\models\stages\_contact_sheet.png`.
   Which are Kelly's and Pander's? Then: how could we *prove* it (hint: DuckStation, scene loader `0x80033324`)?
5. Then the textures: they are the TIM images inside that entry's DFS_ archive.

### Track R: rebuild the model exporter yourself (started 2026-10-13)
Goal: understand, and be able to redo, every step of the BAG2 model export, so the work is yours too.
Each lesson uses real bytes from Heat (entry 129) and ends with one small task for you. You write the code for R5-R6.
- R1. A model = a list of points + triangles that name points by number (Heat's hand: 45 points). `In progress`
- R2. Where a point ends up: the skeleton, parent/child transforms, rotation order (node table, A4).
- R3. How the PS1 draws: CPU -> GTE (geometry chip: rotate, move, project to 2D) -> GPU (fills flat triangles).
- R4. Textures: 4-bit pixels, palettes (CLUTs), texture pages, why one PNG per palette row.
- R5. You write a tiny Python script that prints Heat's node table and one mesh's points (with help).
- R6. You extend it to write a .obj file of the hand and open it in Blender.
- Later: animation streams (A8), hand swaps, then reading the game's own drawing code in Ghidra.

---

## Chores (need you, not practice)
| # | Chore | Status |
|---|---|---|
| C1 | MD5 of the original USA .bin: `Get-FileHash -Algorithm MD5 "Bust A Groove 2 (USA).bin"`. Expected for a byte-perfect rebuild: `A91343A99DDC96854A556DF6461A1587` | Open |
| C2 | Run `python tools\build.py --no-patches` on Windows, then boot `C:\BAG2_build\BAG2CE_USA.cue` in DuckStation (does it reach the title screen?) | Open |
| C3 | Open models in Blender / a viewer, report anything odd, play a few animations (clipNNN) | Attempted 2026-10-12: found 4 export bugs (Heat decal holes, Comet's see-through eyes, Comet's floating props, washed-out vertex colours), all fixed. Then spotted overlapping hands: hand swaps decoded and fixed the same day |
| C4 | Name the dancers (entry → character), and pair main/second costumes (e.g. 123 ↔ 195) | In progress: 123_0 Bi-O, 123_2 Bi-O's head, 125_0 Capoeira (one of the pair), 125_2 Capoeira (the other; no animations), 125_3 spaceship, 127 Comet, 129 Heat. Remaining: 131-157 |
| C6 | Before uploading to The Models Resource: open one archive zip in Blender, run blender_bag2_materials.py, compare with the game in DuckStation (software renderer). Fill in real names for 'Character NNN' folders | Open |
| C5 | Animation speed: play one exported move next to the same move in the game. Does 30 fps look right, too fast or too slow? (Re-export with `--fps N` to try.) | Open |

---

## Log
One line per reviewed assignment: what went well, what to revisit.

| Date | Item | Result | Revisit |
|---|---|---|---|
| 2026-10-11 | BSS loop at `LAB_80038280` | *Demonstrated* by Claude, not counted | do a similar loop yourself in A2 |
| 2026-10-12 | C3 model check (chore) | Caught 4 real export bugs by eye that structural validation missed, then the overlapping hands (led to decoding hand swaps) | keep comparing against the game |
