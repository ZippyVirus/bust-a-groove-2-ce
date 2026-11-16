# Candidate 2026-11-15 (2): two giant Robo-Zs on BAG2 Robo-Z Gold's stage

User: "why was the giant attempts backed out? they should be pushed to candidate dumbass".

`candidate-20261110` fast-forwarded to 6c3cf9a (`claude/robo-giant-20261114`; design `notes/robo_giant_20261114/STAGE11_BOTH.md`,
record `notes/robo_giant_20261114/HANDOFF.md`). Uncommitted files from other sessions in this worktree left alone.

Studio (`integrate.py` here, under `multi_llm.py run --resource ghidra`): live Studio equalled HEAD (`check.log`); the plan
(`robo1_studio.py`) touched Main Executable (six jumps) and Robo-Z Gold (dispatch, INIT block, light mirror + thunks,
placement), 1,052 bytes; `--apply`, export equal to the offline plan, nothing restored (`apply.log`).

Build: `ce_build.py build --experiment community` -> `BAG2_build/candidate`, copied to OneDrive (SHA256 verified).
BIN sha256 `59A8C193C956606C...`, 319,597 sectors, gate **833 OK** (`build.log`).

Cold boots of this image (task DuckStation, `runtime/`): two giants in VS with RETRY, the match to its end and a Comet
stage match after it; one giant both ways and Debug Stage Select with RETRY on stage 11; stage 25 two giants; the select
screen labels. All PASS (`runtime/matrix.log`).
