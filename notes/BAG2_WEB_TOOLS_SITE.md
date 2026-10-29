# BAG2 CE Web Tools account Site

Created 2026-10-23 using the Sites plugin. Audience: owner-private.
URL: https://bag2-ce-web-tools.kahlua6323.chatgpt.site
Project ID: appgprj_6adb8c926a808191a730cddf8cff0711
Version ID: appgprj_6adb8c926a808191a730cddf8cff0711~appgver_8bc07c28b2b88191b7b85c783954a0ce
Deployment ID: appgdep_6adb8d9a8a9481919d8c54364471fc51
Source commit: 2ddd2995e1726c58b084623c0a2f93ee80adf203
Deployment: succeeded; returned URL confirmed by native Sites operation.

Source checkout is sites/bag2-web-tools (its own Sites-managed Git repository).
Read its .openai/hosting.json and reuse the project ID for future updates.
The buildless dist directory contains both self-contained web tools, with
Lettering Studio also at index.html and its import guide at README.md.
No disc, executable, memory card, or emulator state is part of this Site.

Checks: embedded data and local links resolved; browser tested navigation,
144x27 Frida no-CLUT TIM export at (832,482), editing one move and exporting
bag2-move-edits/v1 JSON, then resetting the test draft. The source helper pushed
and packaged the exact saved commit; native private save/deploy succeeded.

Edits/drafts remain in each browser origin's storage; they are not automatically
copied from localhost or shared between devices. Export/import JSON to transfer
move drafts. Asset/game imports still use the local CE build workflow.

## Completed 2026-10-26 update

User's active Chrome tab is the hosted root. Its v1 Texture preset offers
Title panel, Frida select label, Natural size and Custom canvas, with no
Options preset. Earlier verification of local generated HTML did not establish
that the hosted page was current.

Updated both Site dist/index.html and dist/BAG2_Lettering_Studio.html from the
current generated local Studio. Options heading (retail size), Options titles
palette, and single/two-line select presets are included. Move Studio was
hash-checked unchanged. Embedded script passed node --check. Changes committed
in the Site's own repository.

Publication completed on 2026-10-26 after reopening the existing source with a
fresh credential. The source helper successfully reconciled and pushed commit
20d489bc47b2ffb612d54bf30ac9d75d9f951a86 and packaged
BAG2_build/generated/bag2-web-tools.tar.gz.
Saved version: appgprj_6adb8c926a808191a730cddf8cff0711~appgver_973173e96058819185c7ab21247ef9a5
Deployment: appgdep_6adfbbbf60c4819184a9d07d3179f1c5, succeeded.
Owner-private access preserved.

Verification: both hosted HTML scripts passed node --check. Refreshed the
existing Chrome /BAG2_Lettering_Studio tab and confirmed the selected Options
heading preset, Options titles palette, TWEAKS preview at 132x25 and enabled
export buttons. Screenshot: BAG2_build/generated/lettering-options-live.png.
The two hosted HTML files match the current generated local Studio by SHA256.
No disc build or emulator test was needed for this hosted tool update; this
session did not test a downloaded TIM in-game.
