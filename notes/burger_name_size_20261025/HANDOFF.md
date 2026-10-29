# Burger Dog name size, 2026-10-25

User requested Burger Dog's character-select name as big as Hustle Kong's.
Hustle Kong's source/draw box is 177x48; Burger Dog's source is 144x27.
NameLabel_Draw now draws object 22 into a centered 177x48 target rectangle,
using the existing source UVs, native palette, side anchor and scale animation.
The supplied TIM is unchanged. Other characters retain their rendering paths.

Changed the editable C function, imported its one guarded replacement into
the existing Studio program and saved Character Select. Built in place using
python tools/ce_c.py build, which invokes the required ce_build.py wrapper.
Mandatory compatibility gate passed all 24 checks. No additional disc output
directory, publication or memory-card replacement was created.

Cold-booted candidate through native DuckStation MCP. Visually inspected
hustle_kong.png and burger_dog.png side by side: the name boxes match in size
and stay within the panel/name area. Ordinary ONE PLAYER with Burger Dog
rendered the loading screen and reached gameplay; see campaign_loading.png,
campaign_gameplay.png, watch.json and tools.json.

Debug regression: ordinary pad navigation through DEBUG > STAGE SELECT,
Burger Dog alternate costume, ring slot 14. Gameplay reached track 27 with
packed identities A0/80 and stage callback 801DB6B8; debug_watch.json and
debug_gameplay.png record it. Conditional VS loading was tested with the
documented temporary RAM game-type setup because only one controller is
configured. The loading screen retained the text-only HAMM / VS / native CPU
name presentation. This does not establish two-controller VS gameplay.
Final cold boot clears that temporary mode and leaves candidate on Burger Dog.

The previous reported campaign-icon cutoff remains a separate unresolved
report documented in notes/campaign_icons_20261025/HANDOFF.md. This size change
does not claim to fix that issue.
