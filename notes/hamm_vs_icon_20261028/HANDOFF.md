# Hamm hamburger on the campaign versus/loading map

Latest candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
Disc SHA256: `5d0e282c5892a73e5b4be908c6bc2d8731ecc390383c8bbb8a0909bebb3175c5`.
Built through `python tools/ce_build.py build --experiment community`.
Published disc unchanged. `CAMPAIGN_ICONS.json` is hashed in BUILD.json and
records source hashes, compiled bytes, affected package rows and atlas layout.

## Verified cause and change

The old map helper at Main 8002D9DC recognized Frida's route value 19, mapping
it to sprite 13. Every other value >=12 became question-mark sprite 12,
including Hamm's route value 20. `before_hamm.png` reproduces HEAT VS HAMM with
the question mark in an ordinary cold-boot campaign. Hamm's hamburger art was
also absent from the shared loading-map atlas.

The new C helper maps a revealed route value 20 to hamburger sprite 19. Native
values 0..11, Frida 19 -> sprite 13, secrets/other unsupported values -> sprite
12, and hidden-node question marks retain their previous meanings.
The bitmap comes from the existing user-supplied select atlas, object 19's
44x28 hamburger cell, resized to the native map's 35x21 size and quantized to
the original map palette. No BAG1 2D artwork was imported.

## C and Studio implementation

* `decomp/main_executable/readable/campaign_icons.c`: ordinary C identity helper
  and shared-sheet upload wrapper.
* `campaign_icon_bridge.c` in the same folder: minimal native-register bridge,
  assembled from C. Native code passes rival in s3 and visibility in v1 and
  expects s3 back. The bridge calls C, restores ra/sp and preserves the caller's
  actual v0 base instead of hardcoding its prelink address.
* `decomp/hamm/assets/campaign_icon.c`: C bitmap prefix, CLUT bytes and rectangle.
* `tools/campaign_icons.py`: guarded C import and asset-packing backend.

Main addresses:

* 8002D9DC..8002DA07: CE_CampaignMapIconBridge, 44 bytes.
* 80048560..8004859F: CE_CampaignMapIcon.
* 800485A0..800485CB: CE_CampaignMapUpload.
* 80048410..8004845F: complete 20-record CE_CampaignMapRects.
* 80032384: shared P1 common-sheet loader call redirected to the C wrapper.
* 80034704/08 and 800349F4/F8: both map rectangle bases.
* 80034868/6C and 80034BB0/B4: both corresponding height bases (+3).

The code and table occupy untouched tails of previously retired functions.
The active presentation helper at 800483AC exits by 80048404; its following
table allocation begins at 80048410. The model-load helper at 80048520 jumps
out at 80048554 with its delay slot at 80048558; new C begins at 80048560.
Their active prefixes were not modified. The initial import checked exact
original tail bytes; updates check the prior imported bytes. A raw pointer,
jump and branch audit found no outside references into these tails. No area
was enlarged and no original table/Studio program was discarded or reimported.

Records 0..18 are byte-identical to the complete native map table, including
Frida's established record and all five connectors. Sprite 19 is {0,232,35,21}.
The table remains separate from the node-position data following 800569FC.

## Atlas and palette preservation

The original 256x56 sheet occupies VRAM (960,200)..(1024,256); its CLUT is
at (960,197), 16 colors in three rows. The new image grows upward by 24 rows
to (960,176), 256x80 pixels. All old pixels retain their physical positions.
The hamburger occupies y176..196; the three following rows reproduce the
original CLUT byte for byte, since the image upload follows the CLUT upload.
The C wrapper retains virtual V=200 and the original native next-child return.
Thus native/Frida/connector UVs remain unchanged, and Hamm's V=232 wraps to 176.

The asset backend changes all 42 matching P1 shared-sheet copies, including
ported and alternate packages. It also propagates the existing Frida cell
from the canonical Heat sheet into port copies that still carried the blank
original cell. Palette bytes and every other old pixel remain intact.
All non-sheet archive children, code bytes and existing Studio edits survive
repacking. Builder validation rejects a C/Studio byte mismatch.

## Verification and limits

* Mandatory gate: all 50 compatibility tests passed. The added gate checks
  the new record, original image pixels, atlas dimensions and all CLUT copies.
  The existing complete-native-table and matching-height checks remain intact.
* Four final-linked MIPS tests passed: all visible/hidden route values, the
  native-register bridge with several caller bases, SP preservation, upload
  return/origin and bounds of all 20 rectangles.
* Final candidate cold boots: Heat vs Hamm, alternate Hamm vs Frida, Frida vs
  Hamm, Pinky vs Comet, conditional Hamm VS, and Debug loading on Hamm's stage.
  Ordinary cases reached running gameplay past the opening countdown.
* `all_icons_and_connectors.png` and `hidden_question_marks.png` are synthetic
  rendering checks made by temporarily revealing the map and changing route
  bytes/cleared count while paused. The synthetic probe holds loader step 12
  and voice gate 2 to keep the map visible instead of capturing the black
  transition to gameplay. These diagnostic RAM changes are discarded by the
  following cold boot. They do not represent playing a complete campaign.
* `final_hamm_map.png` shows the fixed icon on the final candidate. Ghidra C
  excerpts and named functions/data remain in the primary Studio workspace.

Tests use no emulator save states. Temporary RAM pool settings select test
opponents; the persistent memory card is never replaced or reset and its
SHA256 remains `ef9334a26d9042e28c3243e500c73f6ce08df8b2a365c35e6dac7f398189bac9`.
After screenshots, a fresh cold boot reloads the original pool, controls and
unlocks and leaves the candidate on Rivals (`final_status.json`).
No complete songs, endings or Dance View runs were tested for this UI fix.
