# Demonstration timing display verification, 2026-10-30

Verified the current candidate during a real attract-mode demonstration entered
through the title's idle timeout. No game code changes or rebuild were needed:
the previous CPU-feedback implementation already covers native demo game type 0.
This receipt establishes runtime coverage rather than inferring compatibility
from the shared code path alone.

- Cold-booted the candidate through native DuckStation MCP. Start only skipped
  startup screens; all controller input stopped once native title state 6 arrived.
- Recorded natural states [6, 7, 33, 11]. The demonstration ran native
  game type 0 in main state 11, with both feedback records routed as CPUs.
- Observed yellow and rainbow JUST on **both sides**. Kitty-N and Capoeira were
  the selected native demo dancers. No mode/route, CPU skill, RNG, judgment,
  timing, score, or other gameplay variables were written. No save states used.
- Yellow: native error +5, marker X192. JUST: native error +1, marker X184.
  Each event's expected X was independently computed using the actual native
  seven-point timing/pixel arrays and original interpolation. All matched.
- Captured and inspected demo_p1_kind2/3.png and demo_p2_kind2/3.png. The JUST
  gradient is visible above the native button glow; no moving pink cursor in
  default PARTIAL. Both sides' accepted results were observed simultaneously.
- The complete timing suite now has **20 passing tests**. The added demo
  regression sets native type 0, queues two different native CPU judgments,
  draws both command rows and checks OFF (no feedback), PARTIAL (rainbow and
  yellow, no pink) and FULL (same feedback plus two pink cursor tiles).
- Confirmed 5,926 live timing bytes against the candidate's
  post-relink Game Flow, excluding only the 42 mutable cosmetic bytes.
- BIN SHA256: 7d86de4332029c9271f06ac9d61898b86a4a5d166abb0b2ec4d40739dd368e4f
- Timing ELF SHA256: 5cc57e287127ac5558db8ad37909754cfaa510f7af38a5c33b211f8c933d2500
- This is the same BIN as the preceding single-player CPU acceptance. Its
  existing mandatory compatibility receipt passed 93 checks, Frida/Hamm/Gas-O.
  Since only tests/docs changed, the tested disc bytes and that receipt remain
  unchanged; no redundant disc rebuild was performed.
- Normal mode 1 and Practice mode 2 remained unchanged throughout. The existing
  persistent BAG2_build/memorycards/BAG2CE.mcd stayed mounted, without reset or
  replacement. All owned breakpoints removed and speed restored to 1.
- Candidate left running at BAG2_build/candidate/BAG2CE_USA.cue. No publication.

Reproduce with `python notes/timing_display_20261030/demonstrations/verify_demo.py`.
The driver cold-boots and waits for the real title timeout; it does not jump to
a demonstration by writing native state. `runtime.log`, `results.json`,
`final.json` and `mips_tests.txt` hold actual results and provenance.

Limitations: this was one natural attract-demo pairing. Original PS1 hardware,
every demo pairing, and Dance View playback were not tested by this run.
