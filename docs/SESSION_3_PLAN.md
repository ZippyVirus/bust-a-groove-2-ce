# Session 3 plan: watching the game run (DuckStation)

**Goal:** turn our "likely" findings into "confirmed" by watching the real game. This is **dynamic analysis**: same game, but now we see the values while it runs, instead of reading code.

Do Session 2 first. This plan uses what you find there.

---

## 0. Setup (one time)
- DuckStation is installed at `C:\Users\NinSe\AppData\Local\Programs\DuckStation`. It already scans your project folder for games.
- **Find the debugger:** look for a **Debug** menu in DuckStation's main window. If there isn't one, look in **Settings → Advanced** (or Interface) for an option that shows the debug menu. Menu names differ between DuckStation versions; tell me what you see and I'll adapt.
- The debugger we want is the **CPU Debugger**: registers, disassembly, memory view and breakpoints. It's the runtime equivalent of what you've used in Ghidra.

## 1. Build check (5 min)
```
python tools\build.py --no-patches
Get-FileHash -Algorithm MD5 "Bust A Groove 2 (USA).bin"
```
- Build: it should print `built C:\BAG2_build\BAG2CE_USA.bin`.
- Hash: if it prints `A91343A99DDC96854A556DF6461A1587`, our rebuild is **byte-identical** to the original disc. If not, it isn't, and we compare them before trusting the pipeline.
- Boot `C:\BAG2_build\BAG2CE_USA.cue` in DuckStation and confirm it reaches the title screen.

## 2. Confirm the overlay address
On the title screen, open the memory view and go to `8008F6C0`. Compare the bytes there with the start of overlay body `/2` (I'll show you how to get them with `tools\overlays.py`). If they match, the overlay load address is **confirmed**.
- New concept: **memory view vs. file**. The same bytes, seen at their RAM address while the game runs.

## 3. Your first breakpoint
Put a breakpoint on the XA play function you found in Session 2, then start a song.
- When it stops, read the **registers** panel: the function's first input is in `a0`.
- Write down `a0` for 3 different characters. Compare with your prediction from Session 2.
- New concept: **breakpoint**. "Pause the game when the CPU reaches this address."

## 4. First experiment (the payoff)
While paused at that breakpoint, **change `a0`** in the registers panel to the number you predicted for a Japanese theme, then continue. Listen.
- If you hear the Japanese theme, that's the proof of concept for the JP/EN option.
- Nothing on disk changes. This only affects the running game.

---

**What you'll learn:** breakpoints, registers at runtime, memory view, and changing a value live to test a hypothesis before writing a single patch.
