# Session 2 plan: from the XA table to "which song plays"

**Goal:** understand how the game chooses a (file, channel) for each song, so we can build the Japanese/English theme option.

**How this session works:** I found the relevant code while you slept, but I **haven't written down what it does** anywhere you'd see it by accident. You'll read it yourself, with me guiding. My notes are in `ANSWER_KEY_SESSION_2.md`. Open it only after each exercise, to check yourself.

Each exercise uses only what's already in STUDY_GUIDE.md, plus at most one new instruction (explained when we get there).

---

## Warm-up (5 min)
In Ghidra, go to `8003567C`. Fill in the "boxes" table yourself for the next 4 instructions, the same as the worked example in the study guide. Then check against it.

## Exercise 1: who uses the positions list?
The function at `8003564c` saves each XA file's disc position into a small list in RAM. 
1. Find the `addiu` near `80035670` that builds the list's address. What address is it? (Use `lui` + `addiu`; watch for a negative number.)
2. In Ghidra, go to that address and look at its XREFs. How many places use it?
3. Label the address `XA_FILE_POSITIONS`.

## Exercise 2: read the "play" function
One of those XREFs is inside a function that asks the CD drive to play XA audio.
- New idea, introduced when we get there: how the game sends commands to the CD drive (a command number in `a0`).
- You'll find **one line that picks the channel** and **two lines that pick the file**. Predict from them: if the game asks for track number **4**, which file and channel play? What about track **20**?

## Exercise 3: connect it to your audio map
Using your XA_AUDIO_MAP.md, translate your answer from Exercise 2 into song names. What does that suggest the JP/EN option has to change?

## Exercise 3b: the length table
I'll show you a table of 32 numbers from the US executable, and the same table from the Japanese one. Something in it is surprising, and good news for your feature. See if you can spot it before I say anything.

## Exercise 4: compare with the Japanese executable
I'll show you one line from the same function in the Japanese executable, side by side with the US one. You decide what the difference means for the cut endings.

---

## After that (later sessions)
- Find where each character's track number comes from. It may be in code loaded from BUST2.BIN at run time; see the finding about overlays in RESEARCH.md.
- Test in DuckStation: change one number while the game runs and listen.
- Then design the menu option.

## New tool ready
`tools\bust2bin.py`: `list`, `extract` or `compare` the BUST2.BIN archive. Try:
```
python tools\bust2bin.py list extracted\USA\BUST2.BIN
python tools\bust2bin.py compare extracted\USA\BUST2.BIN extracted\JPN\BUST2.BIN
```
