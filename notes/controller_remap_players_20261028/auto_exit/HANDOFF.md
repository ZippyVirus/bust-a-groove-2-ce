# Apply removed; save when leaving Controller Remap

2026-10-28 candidate SHA256:
`0e7c2dd752ce8ffec7beec38816c5d7058cb1dfb2bdbadabd1b32230188283bd`.

Controller Remap now has six rows, ending with Reset to Default. There is no
Apply option. Triangle from the closed menu saves both changed player drafts
using the existing native card functions, then transitions to Tweaks. Unchanged
exits do not write the card. Triangle inside a dropdown only closes it. The
SAVING frame precedes the synchronous native save; input is blocked during it.
Failure restores active settings and keeps the drafts in the menu, with the
existing error text. Pressing Exit again retries. Reset affects the selected
player's draft and is committed along with the other player's draft on exit.

The existing raw Options 80092828 C export was inspected for the sound-options
comparison: vanilla applies audio settings without a separate Apply row and
its overall Options exit can select the save state when settings differ. This
change retains the prior user requirement that committing remaps saves the
game, now automatically at the remap submenu's exit. It does not replace or
modify the vanilla sound handler.

C implementation: tools/options_menus/remapping.c. Current functions:
CE_RemapUpdate 800A2338, CE_RemapPopup 800A2B14, CE_RemapDispatch 800A2BC4.
Ghidra C exports are decomp/controller_remapping/raw/auto_exit_*. The guarded
Studio import/export receipt and exact function metadata were refreshed and
saved without changing baselines or independent edits.

Built using ce_build.py build --experiment community. Mandatory 39 compatibility
tests and exact relink verification passed. All 20 compiled-MIPS remapping
tests passed, including successful automatic exit/transition, unchanged exit,
dropdown cancel, six-row wrapping, save error rollback and successful retry.

Native DuckStation cold-boot evidence in runtime.json:

* Changed P1 L1 to Jammer and P2 L1 to Up through the actual menu. Both active
  profiles stayed unchanged while editing. Triangle saved 0200/0400 and returned
  to Tweaks. Both redundant card records had valid checksums and expected bytes.
* Cold boot reloaded the two independent profiles. reloaded_p1.png and
  reloaded_p2.png record them. No Apply or Unsaved label exists in the menu.
* Restored the original default profiles through Reset for each player followed
  by Exit. Read the restored card file and confirmed unrelated save fields were
  unchanged. An unchanged exit left the saved file byte-identical.
* final_menu.png was visually inspected. Candidate remains running at normal
  speed on Controller Remap, P1, original profiles saved. No save states, card
  reset/replacement, or publication were used. The wrapper verified its normal
  OneDrive ROM copy.

Real card removal during saving, physical hardware, full matches and new
campaign/Debug/conditional-VS loading runs were not tested for this menu-save
change. The earlier loading checks are recorded in the parent handoff. Card
failure and retry paths were tested using the actual compiled MIPS code with
stubbed native card results.
