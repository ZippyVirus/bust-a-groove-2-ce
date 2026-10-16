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
