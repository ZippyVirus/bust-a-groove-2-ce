# ANSWER KEY: Session 2 (spoilers)

Open this only after you've tried each exercise in SESSION_2_PLAN.md.

All findings are from static analysis (reading the code). None of them has been tested in an emulator yet, so they're **Likely** until we test them in DuckStation.

---

## Exercise 1
- `80035670`: `addiu s2, v0, -23752` with `v0 = 0x80090000` gives `0x80090000 - 0x5CC8 = 0x8008A338`.
- `XA_FILE_POSITIONS` = `0x8008A338`. It has 4 entries of 4 bytes, one per XA file, filled at startup.
- My tool found 4 uses: `80035670` (filled at startup), `8003580C` and `8003584C` (the play function), and `80035958` (a seek function with no known caller).

## Exercise 2: XA play function, USA `80035760`
Key lines:
```
80035774  slti  v0, s1, 32        track must be < 32
800357D0  andi  v1, s1, 0x7       channel = track & 7        (track % 8)
80035820  sra   v0, v0, 3         file    = track >> 3       (track // 8)
80035824  sll   s0, v0, 2         × 4 bytes per list entry
80035828  addu  a1, s0, s2        &XA_FILE_POSITIONS[file]
```
**Track number = file × 8 + channel.**
- Track 4 → file 0 (`BUST2_01`), channel 4.
- Track 20 → file 2 (`BUST2_03`), channel 4.

CD commands used (standard PS1 CD command numbers, sent through what are **likely** the SDK functions `0x80043F5C` and `0x800441CC`):
`11` Mute · `13` SetFilter (file 1, channel) · `14` SetMode (`0xC8`) · `27` ReadS (start reading from the file's position) · `12` Demute.

Related:
- `0x8008A350` (halfword) = the currently playing track, `-1` when nothing is playing.
- `0x8008A354` = elapsed time counter. Code elsewhere in the game reads it, possibly for rhythm timing (Unknown).
- `0x80056B88` = a table of 32 halfwords read by the update function `80035AA8`. It's **likely** the length of each track (values look like seconds: track 0 = 152, Heat's theme is 157 s). When a track reaches its length, it loops or stops.
- In the **main executable**, `80035760` has only one direct caller, `80035B34` (the loop-restart path). Songs are **first** started from the **code overlays** in BUST2.BIN: `tools\overlays.py ... --calls 80035760` finds direct calls in overlays #2 (4), #3 (1), #4 (3), #5 (1) and #6 (1). So the code that decides *which* track number to play for each character is **likely** in an overlay. That's the next investigation.

## Exercise 3
Kelly (US) = track 4; Kelly (JP) = track 20. Comet 2 → 18, Shorty 5 → 21, Kitty-N 7 → 23. **JP = EN + 16** for those four characters.

So the option will probably mean changing which track number is requested for those four characters.

### The surprise in the length table (`0x80056B88`, 32 halfwords)
```
track:  0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
USA:  152 136 164 152 154 170 160 174 146 145 141 156 260 260 260 260
track: 16  17  18  19  20  21  22  23  24  25  26  27  28  29  30  31
USA:    1   1 164   1 154 170   1 174   1   1   1   1  43   1   5 172
JPN:    1   1   1   1   1   1   1   1   1   1   1   1  43   1   5 172
```
- Unused slots hold `1`. Used slots hold roughly the length in seconds, minus a few (Heat 157 s → 152; credits 177 s → 172; Fever Time 44 s → 43; announcer 7.6 s → 5).
- In **JPN**, tracks 18, 20, 21 and 23 are `1` (unused).
- In **USA**, tracks **18, 20, 21, 23** (the Japanese themes in `BUST2_03`) have **real lengths**: the same values as tracks 2, 4, 5, 7.

So the US developers deliberately prepared the US program to play the Japanese themes as tracks 18/20/21/23. That's more than leftover data: something in the US game may be able to request them (a hidden option, a cheat, a debug path?). **Unknown.** This is now a high-value question for the JP/EN option, because the switching logic might already exist.

Also from the table: Fever Time is used as **track 28** (`BUST2_04` ch 4); the other 9 Fever copies have length `1`, so they're **likely** filler. Track 30 is the announcer clip and 31 the credits.

## Exercise 4: the Japanese executable
JPN play function at `800358BC`:
```
800358D0  slti  v0, s1, 224       track must be < 224   (= 28 files × 8)
```
USA: `< 32` (4 files × 8). JPN: `< 224` (28 files × 8: BUST2_01-04 plus BUST2E01-24).

So the US play function **refuses** any track number above 31. The US build can't play the ending audio even if something asked for it. This strongly supports Investigation 1 answer (A): the endings are disconnected dead data on the US disc. It's a code-level confirmation, still pending a runtime test.

---

## Bonus finding (in RESEARCH.md): code outside the executable
The US executable calls functions at addresses **beyond its own end** (`0x8005E800`) and beyond the cleared BSS area (`0x8008F6C0`). For example, `80035518` calls `0x80091C30`. So the game **likely loads extra code from disc at run time** (called *overlays*), probably from `BUST2.BIN`. That means some game logic, possibly including song selection, isn't in `SLUS_011.59` at all.
