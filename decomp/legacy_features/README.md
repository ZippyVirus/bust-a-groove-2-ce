# Legacy feature reconstruction

This is analysis-only readable source, not a production byte owner. The USA
resident executable and Title/Options overlay remain authoritative for retail.
Guarded patches, existing generators, compiled C and canonical Studio retain
their current CE ranges. Nothing here is imported or installed.

`readable/boot_campaign.c` adds four whole retail bodies: new-campaign reset,
logo dispatch, logo completion, and intro-movie update. The 520 retail instruction
bytes are statically reconciled against untouched USA. This number includes
calls into unreconstructed routines and does not count the callees as recovered.
The CE logo wrapper and movie-mask difference are separately identified.

`legacy_ce_dispatch.c` reconstructs the legacy soundtrack, viewer/cancel and
Debug Stage Select producers. `rivals_fragments.c` reconstructs the historical
restore/randomizer and bounded retail/CE rival/icon lookups.
`ending_legacy_fragments.c` reconstructs the CE host-event helper and old bank
initialization fragment. These sources describe explicit custom-register or
mid-function ABIs in comments. C syntax is valid, but replacing the physical
code requires veneers, placement and equivalence validation.

The accepted candidate replaces several producer versions. Its randomizer
restore jumps over the old fill loop; those skipped addresses also hold other
helpers. The viewer uses the existing compiled `CE_EndingViewerDispatch`.
Candidate byte comparisons establish these differences directly. Historical
producer reconstructions must not overwrite the current C or Studio versions.

`annotations.json` supplies names for whole reviewed functions separately from
historical models and bounded interior fragments. The parent integration owner
can reconcile the new names into the owning component annotation files and
quiescent Studio project. This worker did not edit canonical Ghidra or regenerate
shared context packs.

The audit maps all 24 selected patch sources, checks all 771 expected-old
operations in order and retains each operation's old/new/prelink bytes. It
does not close every executable range reachable from these patches. Port
decoder/director, packed menus, retail movie/drawing services and portions of
the ending engine still need dedicated work.

Reproduce the read-only audit:

```
python decomp/legacy_features/audit.py --reference "C:/Bust a Groove 2 CE" --candidate "C:/Bust a Groove 2 CE/BAG2_build/tests/disc-compact-20261112"
```

Outputs and the handoff are under `notes/decomp_audit_20261113/legacy*`.
