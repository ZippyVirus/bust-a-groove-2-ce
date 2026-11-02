# Options style contract

The original VIBRATION dropdown is the reference for new CE dropdowns and
boxes. Preserve its font, palettes, frame artwork, padding, growth animation
and draw order. Boolean dropdowns show **ON above OFF**, selected red (palette
6), unselected blue (palette 5). Saved boolean values remain OFF=0, ON=1.
Changing visual order must never invert an existing setting or its save bit.

The native frame uses a 42x10 inner area, with 8px borders (58x26 overall).
Choice baselines are row Y+3 and row Y+14. The native armed opening phase
starts at 0x0 and grows by 8x2 to 42x10. Reveal text and accept popup input
after growth. Use the existing Options frame and animation helpers, not
replacement artwork. Wider native boxes, such as SOUND's 86x10 dropdown,
retain their own content width and the same border/padding rules.

CE submenu value/frame columns are X=312/304. Vibration uses X=242/234;
the absolute column depends on label length, while its eight-pixel inset
and other styling remain the reference. Soundtrack keeps US above JP.
`tools/options_menus/options_style.h` names the shared dimensions/order.
The frozen `menus_base.c` is a historical baseline, never a styling input.

`tools/test_options_style.py` executes compiled Widescreen/Rivals MIPS with
R3000 branch/load delays and spies on native text calls. It verifies order,
coordinates, highlighting, unchanged Soundtrack layout, and exact equality
between the compiled helpers and their canonical Studio allocations.
`ce_build.py` runs it before every community build, together with the
widescreen sprite regression tests. Do not bypass these gates, change their
expectations to accept a visual regression, or refresh receipts over unknown
Studio edits. Import reviewed C through guarded Studio transactions.

For UI changes, cold-boot candidate and compare Vibration, Widescreen,
Rivals and Soundtrack: opening, resting size, both highlights, confirm,
reopen and cancel/back where supported. Check 4:3 and CE widescreen modes.
Record actual screenshots and limitations in the task handoff.
