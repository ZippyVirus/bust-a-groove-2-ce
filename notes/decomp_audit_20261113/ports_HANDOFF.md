# Ports: feature provenance and sealed handoff

Task `ports`, batch `decomp-evidence-20261113`, worktree `C:/workspace/decomp-ports-20261113`, branch `codex/decomp-ports-20261113`, base `652b143`. No emulator/Ghidra endpoint used. No external workspace programs modified. Integration owner must import/merge annotations and refresh packs under the canonical Studio transaction.

## What this batch actually adds

Eight resident readable bodies, 1,456 retail instruction bytes, reviewed against untouched USA and pinned candidate prelink/linked bytes. Details and limitations: `decomp/port_integration/README.md`; machine-readable evidence: `ports_byte_audit.json`; reproducible capture/guards: `ports_capture.py`. All source remains analysis-only. Existing source owners and binary owners remain intact. No new compiled exact match, behavioral equivalence, runtime compatibility or hardware claim is made.

Shared mode-loader lifetime is synchronous mode replacement: reads mode table80052CBC, loads/decompresses a temporary DBI, installs it at8008F6C0 from80010E50. Main resident installer8001F7E0 copies the body, zeroes header+8 bytes and performs ordered platform calls. Scene_LoadStep remains an opaque whole routine with reviewed excerpts and CE bind wrappers. Fever_LoadStep lifetime is asynchronous load/append after match result, sharing the active dancer/companion clip tables and resident shared camera list. P1/P2 overlays coexist at801CC510/801D3B64; stage at801DB1B8. Each port stage retains BAG1 body at801E17B0 beneath its host wrappers. Roster entries execute within this same lifetime after identities32+ bind into loaded ids25/26.

## Inventory interpretation

The base registry has seven `ports` records, native-id Pinky outside that historical list, and Shorty in `roster` without its own `ports` record. Counting every installed family produces nine dancer identities and eight distinct stage packages because Burger Dog shares Hamm. This is a registry/inventory discrepancy, not evidence that an unlisted family is fully accepted or verified. Do not report eight completely decompiled ports.

| Feature | Existing authoritative producers | Origin and remaining executable dependencies |
|---|---|---|
| Frida | build_frida_model.py, frida_fx.py, frida_stage_ovl.py, decomp/frida_stage/readable, guarded Studio export | BAG1 assets/translated stage machine code plus Heat ABI and CE camera/attack changes. Stage body and imported projected-sprite code remain binary. |
| Hamm | hamm_assets.py, hamm_stage.py, hamm_studio.py, decomp/hamm/hamm_burger.c | BAG1 assets/stage machine code, Heat actor ABI, CE burger/camera/loader adapters. Whole native actor and port stage are not reconstructed. |
| Pinky | pinky_assets.py, pinky_overlay.py, pinky_stage.py, decomp/pinky/overlay | Existing compiled C port at Kelly callback ABI, CE tarot/effect logic, translated BAG1 stage. Existing source is not new coverage; stage remains imported executable code. |
| Gas-O | gaso_assets.py, gaso_overlay.py, gaso_stage.py, decomp/gaso/overlay | Existing C character port at Bi-O ABI, intentional pose lending/attack adapter; imported stage remains binary. |
| Heat (BAG1) | heat1_assets.py, heat1_overlay.py, heat1_stage.py, decomp/heat1/overlay | Existing C port over Heat callback ABI, native shared pose/clip/scene dependencies; imported BAG1 stage remains binary. |
| Strike (BAG1) | strike1_assets.py, strike1_overlay.py, strike1_stage.py, decomp/strike1/overlay | Existing C port at Strike callback ABI including gun/effects, original JP/USA evidence in source; stage body still translated imported code. |
| Burger Dog | bdog_assets.py, bdog_overlay.py, decomp/bdog/overlay, roster.c | Existing C port at Heat ABI, bound identity32, Hamm stage/bonus bridge. Shared stage is not an independent reconstructed stage. |
| Kelly (BAG1) | kelly1_assets.py, kelly1_overlay.py, kelly1_stage.py, decomp/kelly1/overlay | Existing C overlay/hair port at Kelly ABI, bound identity33; imported stage and native companion/pose/clip contract remain. |
| Shorty (BAG1) | shorty1_assets.py, shorty1_overlay.py, shorty1_stage.py, decomp/shorty1/overlay | Existing C overlay/pigtail/companion port at Shorty ABI, bound identity34; imported stage and shared companion services remain. |
| Hiro JP | hiro_jp.py, existing decomp/hiro/hiro_smoke.c | JP assets and restored JP tail using retained USA smoke callees. Four whole prelink DBIs equal generator(retail), but smoke callee reconstruction and full regional equivalence remain open. |
| Lamp bonus bridge | stage_bonus_bridge.py plus Frida/Hamm Studio edits | 44-byte NEW CE callback; first36 bytes equal original Heat stage fragment. Eight distinct stage DBIs match prelink code exactly. Event consumer and natural reachability remain unresolved. |
| Roster/native ids | roster.c, roster.py, native_tables.py, port_registry.py, added_stages.c, archive_dir.c | NEW CE authored source, not decompiled retail. Binding/table/data-window installation relies on opaque Scene_LoadStep, actor builders, callback tables, CD and archive directory services. |

Character models, texture/portrait/name lettering, charts, XA and sound-bank assets do not earn executable decomp coverage. Existing C source snapshots are hashed in the evidence manifest only. That manifest is not proof those exact branch sources produced the pinned candidate.

## Verification and gaps

The candidate changed concurrently between initial and final capture. Final JSON/listings pin prelink EXE09f9e8c63ed73aadc97bfbe0cb4e143dd3623c60595ab5565a8dc12355202438 and linked EXE3bd12943c0f008b2768b8833ef23c7781eacc9688729feed222f98f65b0d64a3. Base registry/source observations do not claim to inventory any newly added content in that updated candidate.

Passed: read-only capture asserts all four Hiro generator outputs equal installed prelink DBIs; all eight stage bridges exactly match; native Heat bonus prefix equality; fixed mode-loader word guards and only-two-word prelink delta; installer/magic equality across retail/prelink/linked. Clip/camera helper windows are byte-identical across all three inputs. C99 MIPS-I/o32 syntax checks with GCC12.3.0 and Wall/Wextra passed for all four new C files, including both mode-loader configurations. `git diff --check` passed. No tests of reconstructed C against executing original code were run. No candidate rebuilt or emulator booted.

New resident Ghidra names requested:8002A6C0 ModeOverlay_Load,8001F7E0 Dbi_Install,8001F884 IsDbiMagic,800123E8 ClipList_Append,80012418 ClipList_BuildLengths,80012490 ClipList_BuildEvents,800140EC CameraList_Append; retain existing800313EC Fever_LoadStep. Use confidence/evidence in annotations; do not create artificial function entries for stage fragments or chain-combined CE pseudocode. The native stage fragment801DC8E0..801DC903 needs a comment only until whole callback boundaries and semantics are audited.

Next verifiable steps: differential-test all eight resident C bodies against original bytes with helper calls stubbed/replayed and real-width RAM layouts, keeping mode frame/stack behavior distinct; verify shared scene loader and actor companion builders; enumerate every imported port-stage function/static callback and reconstruct bounded callees while preserving relink guards. For CE wrappers test deliberate costume dispatch/dual-Fever differences against this pinned candidate. Then integrate source ownership only after exact output or reviewed behavioral acceptance. Existing port gates and ordinary campaign, Debug, VS, full-match result, ending, anchor/movement, camera and sound-bank checks are still required when execution changes. No broad port-completion claim is supported.
