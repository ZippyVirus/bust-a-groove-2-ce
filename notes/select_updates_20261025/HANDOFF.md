# Select-screen assets and headings, 2026-10-25

User requested Hamm's name at Hiro's size, raised/wider Options submenu titles,
the first supplied PNG for Frida, and unlocked slot 23 with Burger Dog art,
the supplied blue background, male and otherwise unknown stats, and the supplied
burger_dog.tim name. User subsequently explicitly chose Hamm gameplay for Burger
Dog. This is an alias, not an independent Burger Dog model/animation port.

Implementation:

- Hamm NameLabel_Draw: 17/24 draw scale; source pixels and palette preserved.
  The supplied Hamm image has 48 visible rows, and Hiro's label has 34.
- CE Options heading: (48,19), height 25, width=source_width*38/source_height.
  Original supplied glyph pixels and the existing retail-palette Studio edits
  remain intact. Tweaks/Soundtrack/Debug/Rivals were visually inspected.
- Frida source: tools/assets/frida/select_art.png, exact attached PNG. Existing
  contain/bottom-align/premultiplied-alpha converter supplies her large portrait.
- Burger Dog: object 22, screen slot 23. Only this final-row cell is enabled;
  objects 20,21,23 stay locked. Male and six unknown fields. Panel RGB is the
  supplied swatch's (74,166,184). Large portrait and no-CLUT name TIM are retained
  in tools/assets/burger_dog/. The existing atlas already contains his dog icon.
- New row-43 allocations: 800BA000 setup, 800BA100 identity alias, 800BA400
  name TIM, 800BB000 portrait. Setup precedes the existing Hamm setup. Alias
  converts object 22 to object 19 before the existing reviewed Hamm costume
  fixup, on both sides. In a match he therefore has Hamm's model, HUD/VS name,
  stage/song routing and costume behavior.
- Row 43 is now imported as CE Additions/Select/CE Select Assets and Hooks.
  Its first-import generator output is frozen. Studio moves the name upload
  rectangle to (960,256), tpage 31, avoiding native sheet 2 at (896,256).
  C selects the separate runtime name descriptor at 800A2DC0 for object 22.
- C importer now accepts the exact complete reviewed Dance View XA route and
  wrapper, in addition to the original Hamm helper. Entry, baseline digest and
  helper bytes remain pinned. Added negative tests reject mutations in its tail.

Shared campaign fix discovered during required runtime checks:

The prior 2026-10-24 repair restored the main map rectangle pointer at
80034704/08 but omitted the separate icon-height pointer at 80034868/6C. That
lookup still read 8002DA37, now code bytes, producing long stretched icon strips
below the current opponent. It now reads native 800569FF (table+3). Connector
height lookup was already correct. The mandatory gate now checks both pointer
pairs. The name texture overlap was fixed separately; it did not explain the
remaining map corruption.

Build and checks:

- Built through python tools/ce_c.py build, which imports/exports guarded Studio
  edits and invokes python tools/ce_build.py build with the existing profile.
- Mandatory compatibility gate: 24 passing candidate checks, including both
  movement guards, campaign pointer pairs, existing Frida/Hamm compatibility,
  supplied Burger Dog assets, safe name upload and alias hooks.
- C importer function suite passed, including the new exact Dance View helper
  acceptance and mutation-rejection checks.
- Native DuckStation MCP cold boots, persistent BAG2_build/memorycards/BAG2CE.mcd.
  No emulator save states or memory-card replacements were used.
- Runtime screenshots and tool/watch logs are in this directory. Early failed
  navigation attempts and pre-fix map captures are retained as investigation
  evidence; final validation is recorded below.

Limitations: no new full-song/result, attacks, Fever or movement-anchor run was
performed because model/animation code was unchanged. The alias inherits Hamm's
existing behavior. One controller is configured, so ordinary two-controller VS
selection is not established by this session. Any forced VS loader check is
identified separately from ordinary campaign and debug navigation.

Candidate remains the latest build at BAG2_build/candidate/BAG2CE_USA.cue.
No publication was requested or performed. Final runtime results follow.

Final ordinary campaign checks on disc SHA256 c447fa47095c5b5656777a091185d4993fb9f42786266c03639c7b8a4f04f1f6:

- Heat, Frida, Hamm and Burger Dog each cold-booted from the title, entered ONE PLAYER, showed the repaired route map and reached gameplay. Packed P1 identities were 00,40,80,80 respectively. These were pad-driven, without RAM writes.
- DEBUG > STAGE SELECT: Burger Dog selected with Circle (alternate) and stage ring slot 14. Reached gameplay with packed identities A0/80 and track 27, confirming Hamm alternate versus CPU Hamm on Hamm stage. This was pad-driven.

- Conditional VS loader: cold boot, normal ONE PLAYER selection of Burger Dog,
  then paused at CE_DebugScene_LoadStep entry (8002D8D8), before its saved-type
  capture, and changed only RAM g_GameType at 8005E6A4 to 2. Actual VS loading
  showed HAMM / VS / COMET / NOW LOADING, with no incompatible portrait panels
  or campaign map. It reached the stage but stopped on CONTROLLER REMOVED because
  port 2 is not configured. This verifies the affected loader presentation only,
  not a playable two-controller VS match. The file named
  conditional_vs_burger_gameplay.png is that controller-removed screen, not
  evidence of gameplay; the harness's clock-only completion condition was too
  permissive for this forced scenario. Ordinary campaign/debug gameplay claims
  above were separately visually inspected.
- Native MCP confirmed the mounted candidate path and valid persistent card
  BAG2_build/memorycards/BAG2CE.mcd with BASLUS-01159 present. Final cold boot
  clears the forced RAM mode and leaves candidate on Burger Dog's select screen.

User-reported extra game-list entry cleanup: deleted compiler intermediates menus.elf, presentation.elf and both hamm_burger_*.elf files after checking their exact generated paths. Changed their compiler output extensions to .linked to prevent DuckStation from recognizing them as games. select_functions.elf remains an explicitly excluded compiler intermediate. No disc image or card was deleted.
