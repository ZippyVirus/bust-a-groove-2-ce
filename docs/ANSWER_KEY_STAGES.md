# Answer key: stage identification (Dylan is working this out; merge into RESEARCH.md after review)

Started 2026-10-14 in the "stage textures for Pander and Kelly" thread.

## Stages have no names, only numbers. **Confirmed (static)**
- No filenames inside BUST2.BIN (DF2_/DFS_ are offset/size tables only). No stage-name strings found in the exe.
- Stage table, USA exe `0x80056958`: **u16** BUST2.BIN entry numbers, index = stage number.
  ```
  stage: 0   1   2   3   4   5   6   7   8   9   10  11  12
  entry: 234 243 233 244 236 242 238 237 235 231 232 241 245
  ```
  then 0 x1 padding, then the "random of 3" list for stage 6: 238, 239, 240.
- 238/239/240 are three different DFS_ blocks of identical size (517,844), same layout
  (DBI_, SEDT, 8 TIMs, model, anim); different MD5s, and the exported meshes look the same (dome). Variants of one stage.
- Each stage DFS_: [0] DBI_ stage overlay, [1] SEDT, [2..] TIMs (the textures), then model, then camera/anim block.
  236 has 6 TIMs; 238-240 have 8.

## Not yet known
- Which stage number belongs to which character. ~~Hypothesis: stage number = character number~~ (2026-10-14: Dylan
  recognises 238-240 as **Capoeira's** stage (char 10) but it sits in slot 6, so the hypothesis is likely wrong)
  (0 Heat ... 4 Kelly ... 6 Pander ... 11 Robo-Z, 12 TV studio), giving Kelly = 236, Pander = 238/239/240 (random).
  **Unknown**: not checked in code or at run time. Dylan to identify visually from the contact sheet, then confirm
  in DuckStation (breakpoint on the scene loader `0x80033324` reading the table).

## Proof the table is u16, from the code that reads it **Confirmed (static)**, found 2026-10-14
Scene loader, USA exe:
```
800341ac lui   v0,0x8005
800341b0 lbu   v1,-0x5cf8(a0)     ; stage number (1 byte, from a game variable)
800341b4 addiu v0,v0,0x6958       ; v0 = 0x80056958 (the table)
800341b8 sll   v1,v1,1            ; stage number x 2 (each slot is 2 bytes)
800341bc addu  v1,v1,v0
800341c0 lhu   a0,0(v1)           ; load halfword unsigned = the 2-byte entry number
800341c4 jal   0x8001f5e8         ; load that BUST2.BIN entry
```
Random stage, `0x80034158`-`0x80034194`: rand() (`0x8004B5DC`) mod 3 (multiply by 0x55555556 = divide by 3),
x 2, + `0x80056974`, `lhu`. So the list after the padding zero really is "pick one of 238/239/240". Which stage
number takes this path is not yet traced.

Stage number variable: the `lbu` at `0x800341b0` reads `0x8008A308` (Ghidra-resolved; a0 = 0x80090000 there). **Likely** the current stage number; confirm in DuckStation (watch it change between stages).

## Why 0x80033324 is called the scene loader (re-checked 2026-10-14)
Table reads + `jal 0x8001F5E8` (load BUST2.BIN entry) inside it: char overlay `0x80033FA4`/`0x800340B0`, ending host
`0x8003406C`, random stage `0x80034170`, stage `0x800341B4`, ending props `0x80034280`, char model `0x800342A4`/`0x800343C4`.
Function role name = inference from this pattern (Likely); the table reads themselves are Confirmed (static).

## 238/239/240 differ only in textures **Confirmed** (byte compare, 2026-10-14)
Sub-items 0-4 (DBI_, SEDT, 3 TIMs), 10 (model) and 11 (camera/anim) are identical; TIMs 5-9 (5 x 32,928 bytes) differ.
One stage, three texture sets, picked by rand() mod 3. Dylan identified the stage as Capoeira's (**Likely**, by eye).

## Dylan's visual identification (2026-10-14, by eye from the contact sheet; **Likely**)
231 Bi-O · 232 Capoeira · 233 Comet · 234 Heat · 235 Hiro · 236 Kelly · 237 Kitty-N · 238-240 the psychedelic
mid-section of Pander's stage (no TV / usual area) · 241 Robo-Z · 242 Shorty · 243 Strike · 244 Tsutomu · 245 credits.
(Corrects his earlier "238-240 look like Capoeira".)
Lined up with the table (slot -> entry), this gives slot N = character N for all 12 (0 Heat ... 11 Robo-Z) + 12 credits.
So the "stage number = character number" hypothesis HOLDS after all (two independent lines of evidence agree).
Not yet told to Dylan: he is asked to line the two lists up himself.
Open: where Pander's TV / usual area comes from (not in 231-245?). Possibly the stage overlay switches scenes or loads
another entry. **Unknown**.
Filename suffix: bag2_<entry>_<n>.glb, n = index of the model block inside that entry's DFS_.

## Pander's stage investigation (2026-10-14, static) 
- Stage number is set right before each SceneLoader call (exe `0x8001E2D0`, overlay #4 `0x80096578`/`0x80099CA0`/`0x8009D95C`,
  overlay #6 `0x80091C6C`) from the character byte at `0x8005FB56` (**Likely** the opponent / stage owner). If it is >= 12
  (hidden characters) it is remapped by the byte table at exe `0x80052E14`-12: chars 12-17 -> stages 5,2,10,7,4,8. **Confirmed (static)**
  Overlay #3 (ending) sets it to 12 at `0x80092510`.
- SceneLoader `0x8003413C`-`0x80034148`: `if stage == 6` -> random 238/239/240, else StageTable. **Confirmed (static)**
- No stage overlay (231-245) writes the stage number; the entry loader `0x8001F5E8` is called only from the exe
  (`0x80031480`, `0x8001F6E0`, and SceneLoader). So nothing found loads a second stage for Pander. **Confirmed (static)**
- Dome model (238/10) uses only texture slot 0 (cyan TIM). The 5 differing TIMs (photo collages, 4 palettes each)
  are NOT used by the model -> drawn some other way, Likely by the stage overlay code (screens/"TV" images?). **Unknown** how.
- Open: what Dylan remembers as "the TV and usual area". Needs DuckStation: breakpoint `0x80034198` (a0 = entry) and
  watch `0x8001F5E8` calls during Pander's song.

## Runtime check (DuckStation, Dylan, 2026-10-14) **Confirmed (runtime)**
Breakpoint `0x80034198` hit when Pander's stage was selected; after one step (load delay slot) a0 = 0xEE = entry 238.
So stage 6 = random 238/239/240 is confirmed at run time. Still open: the "TV and usual area".
Resolved 2026-10-14: Dylan's screenshot (white room, TV showing static) is Pander's stage = entry 238, loaded at the
breakpoint above. The "TV and usual area" and the psychedelic section are one stage (238/239/240); the model export
just showed it from outside, unlit and unanimated. **Confirmed (runtime)**: entry. **Likely**: TV static = noise square
in TIM 2; photo TIMs 5-9 = TV pictures (how the code draws them: Unknown).
Final answer: Kelly = stage 4 = entry 236; Pander = stage 6 = entries 238/239/240 (random). Textures:
BAG2_decoded\textures_USA\stages.zip -> stages\236, stages\238-240.

## How the TV photos are displayed (started 2026-10-14)
- Photo TIMs 238/5-9: 4bpp 256x256, VRAM x = 576, 640, 704, 768, 832 (y 0), each with 4 CLUT rows (grey ramps) at
  (960/976/992/1008, 48) and (1008, 44). Each TIM = 4 photos of 128x128, one palette each -> 20 photos per variant,
  60 in total. **Likely** (palettes are distinct grey ramps; quadrant-per-palette not yet proven).
- Stage overlay 238/0 has NO immediate constants for those CLUT ids (0xC3C-0xC3F, 0xB3F) or VRAM x values, so it doesn't
  hard-code them (Kelly's 236/0 does contain 640/704/768/960). The TV texture choice is probably computed or read from data. **Unknown**.
- Plan with Dylan: (1) DuckStation VRAM viewer: see the photos at x 576-895; (2) find the TV polygon / its texture
  values at run time; (3) find the code that changes them.
- Runtime 2026-10-14 (Dylan screenshot): TV shows the "screaming woman" photo = entry 238, TIM 6 (VRAM x 640, CLUT x 976,
  rows y 48-51 -> CLUT ids 0x0C3D, 0x0C7D, 0x0CBD, 0x0CFD; 4-bit tpage low bits 0x0A). Photos confirmed shown on the TV.
  VRAM viewer showed the photo block right of the top framebuffer as predicted.
- Stage overlay 238/0 (base 0x801DB1B8, 62/89 internal calls land on prologues -> Likely) calls libgpu: GetTPage
  0x8004ACFC (x2), SetPolyFT4 0x8004AE6C (x7), SetSemiTrans 0x8004AD9C, SetDrawMode 0x8004AF6C, rand 0x8004B5DC (x52).
  0x801DF79C: GetTPage(2 = 16-bit, abr, x = n*256, y = 0/256) on a POLY_FT4 with CLUT 0 -> textures FROM THE FRAMEBUFFER:
  **Likely** the psychedelic feedback/trail effect. 0x801DB738: grid of FT4s with u = 0xC0-0xDF from the cyan TIM.
  Which code picks the TV photo: still Unknown.
- Next (guided): Dylan computes CLUT ids from (x,y), searches RAM for them while the photo shows (memory scanner),
  then a write breakpoint on the hit to catch the code that chooses the photo.
