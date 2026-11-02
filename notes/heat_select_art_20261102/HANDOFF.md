# Character select portraits, 2026-11-02

User supplied Heat's 152x227 transparent PNG, stored at tools/assets/heat/select_art.png.
Both Heat versions use it at its authored size, top-left in the existing 152x240 slot.
Hamm, Pinky and Gas-O have explicitly empty portrait areas. Frida and Burger Dog retain
their supplied art. Gas-O's previous Bi-O substitute was removed at the user's request.

The new CE variant package uploads a transparent palette for registry portrait -1.
Its cache key is distinct from the initial 0xFF sentinel and from the native object key,
so cursor moves, back steps, player two and stage-select reloads refresh the portrait.
Heat's supplied TIM is appended at 800D0000 in the already loaded row 212. The stage
preview and all Studio component baselines/edits remain preserved. No original code
or original discs are changed. Portrait_Upload (80092100) is already Confirmed and
reconstructed in select_panels.c, with matching raw/linked evidence. Reviewed that
routine and the NEW CE upload/cache logic before editing.

Pre-integration: compiled MIPS package is 7240 bytes, below the Heat stage preview.
Runtime validation and final candidate details will be recorded after integration.
