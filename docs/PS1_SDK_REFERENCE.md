# PS1 and PsyQ quick reference for decompiling Bust a Groove 2

A lookup sheet for reading Bust a Groove 2 code, written for both people and the local model.
General PS1 facts are standard hardware/SDK knowledge (see the psx-spx documentation).
Project addresses come from our own notes and keep the status those notes give them.

## The hardware (and what is not there)

The PS1 has: an R3000A CPU, the GTE (geometry coprocessor, cop2), the GPU, the SPU (sound),
MDEC (video decoder), the CD-ROM controller, DMA, three timers, and the SIO/pad/memory card ports.
It has **no** VDP, VIF, VU, SIF, EE or IOP. Those names belong to the PS2 or Saturn.

## Memory map

| Range | What |
|---|---|
| `0x80000000-0x8000FFFF` | BIOS kernel area in RAM |
| `0x80010000-0x801FFFFF` | Game RAM (2 MB in total, mirrored at `0x00000000` and `0xA0000000`) |
| `0x1F800000-0x1F8003FF` | Scratchpad, 1 KB of fast RAM |
| `0x1F801000-0x1F802FFF` | Hardware I/O registers |
| `0xBFC00000-0xBFC7FFFF` | BIOS ROM (512 KB) |

## I/O registers

| Address | Register |
|---|---|
| `0x1F801040` | Joypad / memory card SIO |
| `0x1F801070` / `0x1F801074` | Interrupt status (I_STAT) / interrupt mask (I_MASK) |
| `0x1F801080-0x1F8010FF` | DMA channels and control |
| `0x1F801100-0x1F80112F` | Timers 0-2 |
| `0x1F801800-0x1F801803` | CD-ROM controller |
| `0x1F801810` / `0x1F801814` | GPU GP0 (draw commands, data) / GP1 (display control, status) |
| `0x1F801820` / `0x1F801824` | MDEC |
| `0x1F801C00-0x1F801FFF` | SPU |

BIOS functions are called by jumping to `0xA0`, `0xB0` or `0xC0` with the function number in `t1`.

## CD-ROM commands (Cdl numbers)

Small numbers passed as the first argument of a PsyQ CD call are these commands.

| No. | Name | No. | Name |
|---|---|---|---|
| `0x01` | Nop / Getstat | `0x10` | GetlocL |
| `0x02` | Setloc | `0x11` | GetlocP |
| `0x03` | Play (CD audio) | `0x13` | GetTN |
| `0x04` | Forward | `0x14` | GetTD |
| `0x05` | Backward | `0x15` | SeekL |
| `0x06` | ReadN | `0x16` | SeekP |
| `0x07` | Standby | `0x19` | Test |
| `0x08` | Stop | `0x1A` | GetID |
| `0x09` | Pause | `0x1B` | ReadS (read without retry, used for streaming and XA) |
| `0x0A` | Init | `0x1C` | Reset |
| `0x0B` | Mute | `0x1E` | ReadTOC |
| `0x0C` | Demute | | |
| `0x0D` | Setfilter (XA file and channel) | | |
| `0x0E` | Setmode | | |
| `0x0F` | Getparam | | |

### Setmode bits

| Bit | Meaning |
|---|---|
| `0x80` | Double speed |
| `0x40` | XA-ADPCM real-time audio playback |
| `0x20` | Whole 2340-byte sectors instead of 2048 |
| `0x08` | XA filter on (only play the file/channel set by Setfilter) |
| `0x04` | Report interrupts while playing CD audio |
| `0x02` | Auto-pause at end of track |
| `0x01` | CD-DA audio on |

Example: `0xC8` = double speed + XA audio + filter. That is the usual XA music setup.

### SDK structures and calls

- `CdlLOC` (4 bytes): minute, second, sector, track. The first three are BCD.
- `CdlFILTER` (4 bytes): file, channel, 2 bytes of padding.
- `int CdControl(u_char com, u_char *param, u_char *result)` returns 1 on success and 0 on failure, so games retry in a loop. PsyQ also has `CdControlB` (waits for completion) and `CdControlF` (doesn't wait). Same arguments.
- `CdlFILE *CdSearchFile(CdlFILE *fp, char *name)` finds a file's disc position by name.

## Bust a Groove 2 (USA) addresses we know

All of these are from static analysis unless marked otherwise. Check the cited note before relying on one.

| Address | What | Status | Source |
|---|---|---|---|
| `0x80035760` | XA music play: `play(track, flag)`. Track < 32; file = track >> 3, channel = track & 7. Commands Mute, Setfilter, Setmode `0xC8`, ReadS (retried), Demute. Returns 0, or -1 if refused. | Likely (call hits Confirmed at runtime) | `docs/ANSWER_KEY_SESSION_2.md`, `docs/ENDINGS.md`, `notes/FRIDA_PORT_RESEARCH.md` |
| `0x80043F5C`, `0x800441CC` | SDK CD control calls used by the play function: `0x80043F5C` = `CdControl`, `0x800441CC` = `CdControlB` (its return value is retried) | Confirmed (PsyQ signature match) | `docs/PSYQ_SIGNATURES.md` |
| `0x8003564C` | Startup: finds the 4 XA files and fills `0x8008A338` (calls `0x80040FCC` = `CdSearchFile`, Confirmed by signature match) | Likely | `docs/RESEARCH.md` |
| `0x8008A338` | XA file positions: 4 × `CdlLOC` | Likely | `docs/ANSWER_KEY_SESSION_2.md` |
| `0x8008A348` | Halfword: bit 0 of the play function's second argument | Purpose Unknown | read from code |
| `0x8008A34C`, `0x8008A358` | Start position packed as `minute<<16 | second<<8 | sector` | Likely | read from code |
| `0x8008A350` | Halfword: track now playing, -1 = none (play refuses while not -1) | Likely | `docs/ANSWER_KEY_SESSION_2.md` |
| `0x8008A354` | Elapsed-time counter, cleared on play | Likely | `docs/ANSWER_KEY_SESSION_2.md` |
| `0x8008A35D` | Byte: current XA channel (track & 7) | Likely | read from code |
| `0x80056B88` | 32 halfwords: track lengths (about seconds) | Likely | `docs/ANSWER_KEY_SESSION_2.md` |
| `0x80035AA8` | XA update (loops or stops at the track length) | Likely | `docs/ANSWER_KEY_SESSION_2.md` |
| `0x800358C8` / `0x80035BE0` | XA stop / set volume | Likely | `docs/ENDINGS.md` |

Code above `0x8008F6C0` (for example `0x80091C30`) is overlay code loaded from `BUST2.BIN` at run time, so it doesn't appear in `SLUS_011.59`. See `docs/RESEARCH.md`.
