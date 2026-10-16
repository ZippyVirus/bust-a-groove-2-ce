# Ending subtitles and effects investigation

2026-10-15. Investigation only; no new disc patch or publication.
Main disc: `C:/BAG2_build/BAG2CE_USA.cue`, MD5
`9c31297c62a2e233a8b7e61a646acad3`.

## Confirmed subtitle failure

Entered Heat's ending through the published DEBUG menu, Robo-Z route, normal
character/difficulty selection and a score-assisted victory. Two cheats were
already active when this investigation started; none were added or toggled.
No old emulator save state or injected script pointers were used.

An execution breakpoint at `0x80093510` hit at ending timer 0, while preparing
the first type-4 image sprite from script slot 3. Registers:

```
PC = 80093510
s2 = 8009597C  # glyph/sprite record
s5 = 8009570C  # texture descriptor
s6 = 1         # sprite count
s7 = 801C9DB4  # active display entry
```

Descriptor `0x8009570C` was still identical to its uninitialized source bytes:

```
c8 f6 08 80 00 00 ff ff ff ff ff ff ff ff 00 00
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
```

The rendering code reads descriptor UV bytes at +0x0E/+0x0F, CLUT at +0x14,
and texture page at +0x16. Its usual width/height fields at +0x10/+0x12 are also
zero. Thus the sprite is drawn using an unprepared texture descriptor. This is
a concrete rendering fault, independent of whether the original Japanese text
has been translated. At timer 1020 the descriptor was still unchanged.

Pointer chain verified against source:

```
Heat image-list table: 8009A1A0 -> 80095E8C
first group:           80095E8C -> 8009597C, count 1
first sprite:          8009597C -> 8009570C
```

The corresponding Japanese pointers are 8009A4C0 -> 800961AC -> 80095C9C ->
80095A2C. The original descriptors likewise start uninitialized; successful
resource preparation must populate them at runtime. Do not "fix" the source
descriptor by guessing a VRAM address.

Provisional diagnosis: the restored script/display path is active while the
initial dialogue texture preparation is incomplete or targets the wrong list.
The exact skipped/misdirected initialization call has NOT been isolated yet.
Next: compare Japanese and CE runtime writes to the matching descriptor, then
trace backward to its resource loader and selected archive entry. Inspect the
initial texture banks, not just later dialogue bank changes.

Useful existing loaders in USA stage overlay: 80091E24 (streamed bank handling)
and 80091F50 (loads a bank and invokes 8002FF80 on a descriptor list). The latter
uses file table 80099C24 and descriptor pointer table 80099CFC. For Heat the
first descriptor-list pointer is 800956AC, containing 8009570C as its third
48-byte descriptor. Calls from stage-command dispatcher are at 800921EC,
80092214, 80092228 and 80092254. These addresses are investigation leads, not
proof that these calls alone need patching.

## Effects: event execution works, remaining visual failure not isolated

The published disc and live RAM contain the revised host-event loop from
`patches/ending_host_events.patch`, including the load-delay nop at 80092618.
An obsolete first-version loop is not the cause in this observed run.

At ending timer 1020 (0x3FC), the slot-7 event reached 80092654 with:

```
a0 = 0x67
s0 = 801C9E7C   # slot-7 list variable
s1 = 2
```

The actor dispatcher 80030600 received host actor 8014A270 and action 0x67.
At 8003069C its callback was 801D5370, the host action handler. This handler's
0x67 case at 801D56D0 called 800482F4 via 801D5A44 (VRAM/palette copy path),
then wrote effect state 2 to 801D92F0. A write watchpoint confirmed that state
change; PC after the watched store was 801D5D94, ra 801D5A4C.

This disproves the blanket explanation that CE never dispatches host effects.
It does not prove that every fire/smoke sprite, host animation, sound effect,
or ending works. The remaining reported missing visual has NOT been pinned
to a specific failing command or renderer. A shared resource-initialization
fault is plausible, but remains a hypothesis until a failing effect is traced.
The user was asked which character/effect they observed.

Also do not interpret the USA host DBI being 180 bytes smaller as proof that
180 bytes of effects functionality were deleted. The compared host handlers
contain substantial compiler/register-allocation differences and retain the
tested action. Any removed functionality needs instruction-level evidence.

## Evidence and session state

Evidence is under `notes/ending_issue_research/`:

- USA/CE/JPN stage disassemblies and raw stage bodies.
- USA/JPN host and TV-studio disassemblies.
- Japanese resident-loader disassembly for 80030000..80036FFF.
- `CE_stage_live.bin`, a live RAM dump; expected runtime descriptor/data changes
  mean its full hash need not equal the source overlay body.
- `heat_before_cg_frame1020.png` and JSON runtime evidence.

All investigation breakpoints/watchpoints were removed. Speed restored to 1.
The session is left paused immediately after Heat's first tested host palette
event so the state remains inspectable. Existing cheats and the persistent
memory card were not modified. The main/candidate disc images are unchanged.

Earlier documents describing the full ending restoration as tested should
not be read as validation of subtitles or all effects. Prior validation proved
boss launch, ending routing and music-script progression, with those limits
already recorded in DEBUG_MENU_IMPLEMENTATION.md.

## 2026-10-16: missing initial bank load found (Claude)

Static JPN/USA comparison of the ending update's state 1 found the skipped
initialization the section above was looking for. JPN, after the ending resource
load `80092974`, calls `800921BC(character, 0)` at `80092B9C`, then sets state 2.
USA (`800927F8`) calls the resource load `8009278C` and sets state 2, but never
calls the equivalent `80091F50(character, 0)`. The script bank-change command
(`80092238..80092258`) increments a counter at `801C9E92` that ending init sets
to 1 (`80092738`), so it only ever loads banks 1+. Bank 0 (Heat: file 314,
descriptor list `800956AC`, which contains `8009570C`) was never prepared.

New `patches/ending_initial_bank.patch` redirects `80092940` to a stub at
`800926A4` (free after `ending_host_events.patch`) that performs the JPN call
and the original state-2 store. Tables checked: all 18 IDs have a bank-0 file
and descriptor list (IDs 12..17 share file 468 / `801D90FC`).

Runtime test 2026-10-16 (MCP DuckStation fork from
`tools/duckstation-windows-x64-release`; the AppData stock build has no MCP):
cold-booted the candidate, no active cheats, Options -> DEBUG -> ENDING VIEWER
-> Heat. Breakpoint at `800926B0` hit (ra `80092940`). Before the call
`8009570C` was still the uninitialized source bytes; after it the descriptor
held UV/size/CLUT/tpage data and `801C9E68` = `800956AC`. Subtitles rendered
cleanly at every sampled point: the English opening card, the Japanese studio
lines, CG captions (3-line ones too) and credits. The ending returned to the
title (state 7). Screenshots: `ending_issue_research/ce_bank0_*.png`.
Published as `BAG2_build/BAG2CE_USA.cue` (bin SHA256 `28866d47...28de`) and
cold-booted with the CE card mounted.

## 2026-10-16: per-frame character effects restored (Claude)

Cause: JPN's ending draw code calls `perframe[character]()` every frame
(JPN `800944DC`, table `8009A558`), gated on fade < 0xFF. The US build removed
both the call and the table; the US updaters (Heat `8008FA90`, ID 1 `80091340`,
overlay ones for IDs 2..17) survive but nothing references them. Script events
still set effect state through the per-character handlers (table `80099900`),
but nothing animated or drew the effects.

Fix: `ending_effects_table.patch` (exe) puts a stub plus an 18-entry table in
dead exe function `8002EC64` (no reference in the exe or any overlay; the JPN
counterpart `8002FEEC` is unreferenced too). `ending_effects_hook.patch` changes
overlay #3 `80094140` `jal 8002F1EC` to `jal 8002EC64`; the stub calls the
updater, then tail-jumps to `8002F1EC`. Table entries for IDs 2..17 come from
instruction matching of the character overlays against JPN (same offset from
each handler; ID 6 is `jr ra` in both versions).

Reference method: the JPN disc has no DEBUG menu, so its ending was launched
from the title by writing the same values the viewer writes, at JPN addresses:
state `8005D3D4`=33, overlay mode `8005F7CC`=3, next state `8005F7C8`=26,
P1 character `8005E6A0`, with `8005E668`/`8005E6C8` cleared. JPN ending timer is
`801CA250`. CE used the USA addresses (`8005E7B4`, `80060CC4`, `80060CC0`,
`8005FB90`, `8005FB58`, `8005FBB8`) and timer `801C9EA0`. Frames were captured
by pausing at identical timer values.

Runtime result (Heat): the stub is first entered at timer 0 from `80094140` and
dispatches to `8008FA90`. At timer 7620 the fire behind the host matches JPN
(`jpn_heat_fire_t7620.png`, `ce_effects_heat_fire_t7620.png`); the previous
build had none (`ce_before_effects_t7620.png`). Published and cold-booted.

Follow-up checks on the published build (Heat), against JPN at matching timers:
- Cake: thrown at timers ~1600-1680 in both; absent in the pre-fix build.
- Cake SFX: JPN calls its SFX function with `0x220B` at 1608 (from Heat's cake
  code) and `0x220A` at 1638 (script slot 8). CE now does both (`8002D230`, ra
  `80090194` / `8009264C`). The pre-fix build only played `0x220A`: the cake
  sound is triggered by the per-frame code, which never ran.
- Fire behind the host at ~7615-7650 and the flames over the character during
  the credits (~11280-11440) match JPN.
CG section skipped (stills only). IDs 1..17 are untested at runtime.

Still open: fire/cake/smoke. Heat's handler (`8008F858`, case 0 at timer 0)
uses the bank-0 list `800956AC`, so these sprites may now be fixed too, but
2 fps stills of the fire window (host actions 101-106 at timers 1020-1950,
`ce_bank0_heat_t1026.png`) showed no fire sprite. That's unconfirmed either
way without a JPN reference capture at the same timers. Next: capture JPN at
those timers and diff `8008F858` against JPN `8008FA20`.
