# Qwen drafts (all UNVERIFIED)

| Address | Guessed name | Summary | Status | Date | Minutes | File |
|---|---|---|---|---|---|---|
| 0x8003564C | XA_file_lookup | This is a one-time startup routine that prepares the XA (eXtended Audio) CD audio system for Bust a Groove 2. | UNVERIFIED | 2026-10-21 14:30 | 14.1 | [8003564C.md](8003564C.md) |
| 0x800356F8 | Stop_XA_Audio | What it does (Confirmed): This is the XA-audio stop / reset routine | UNVERIFIED | 2026-10-21 14:47 | 4.9 | [800356F8.md](800356F8.md) |
| 0x8001F0C8 | copy_struct_16 | This function performs a 16-byte (4-word) structure copy from the source structure pointed to by the second argument (a1) to the destination structure pointed t | UNVERIFIED | 2026-10-21 14:54 | 1.6 | [8001F0C8.md](8001F0C8.md) |
| 0x8002D230 | FUN_8002D230 | This is the sound-slot allocator for the game's resident SFX system | UNVERIFIED | 2026-10-21 15:02 | 7.6 | [8002D230.md](8002D230.md) |
| 0x80018068 | FUN_80018068 | FUN_80018068 is a one-line thunk (Confirmed) | UNVERIFIED | 2026-10-21 15:03 | 1.3 | [80018068.md](80018068.md) |
| 0x8001F970 | ? | (see draft) | UNVERIFIED | 2026-10-21 15:10 | 6.4 | [8001F970.md](8001F970.md) |
| 0x8001F8CC | FUN_8001F8CC | This is a tiny table-lookup helper that, given a base pointer and an index, returns: | UNVERIFIED | 2026-10-21 15:13 | 3.7 | [8001F8CC.md](8001F8CC.md) |
| 0x80023D90 | FUN_80023D90 | FUN_80023D90 is a bounded retry / polling wrapper | UNVERIFIED | 2026-10-21 15:16 | 2.5 | [80023D90.md](80023D90.md) |
| 0x80030600 | actor_dispatch | This is the actor event dispatcher for Bust a Groove 2's character action system. | UNVERIFIED | 2026-10-21 15:25 | 9.0 | [80030600.md](80030600.md) |
| 0x80038F64 | FUN_80038F64 | The function allocates 8 bytes of stack space, initialises a local counter to 13 and a loop index to 0, then multiplies the counter by 13 a total of 60 times (c | UNVERIFIED | 2026-10-21 15:27 | 1.9 | [80038F64.md](80038F64.md) |
| 0x8001FD40 | calc_text_width | What it does: Computes the total pixel width of a null-terminated string of text, given a font/style index | UNVERIFIED | 2026-10-21 15:34 | 7.4 | [8001FD40.md](8001FD40.md) |
| 0x80014068 | FUN_80014068 | What it does (Confirmed by code): | UNVERIFIED | 2026-10-21 15:37 | 3.2 | [80014068.md](80014068.md) |
| 0x8002DDE4 | ? | (see draft) | UNVERIFIED | 2026-10-21 15:49 | 11.5 | [8002DDE4.md](8002DDE4.md) |
| 0x800302CC | FUN_800302CC | FUN_800302CC is a thin stack-buffer wrapper | UNVERIFIED | 2026-10-21 15:52 | 3.1 | [800302CC.md](800302CC.md) |
| 0x8001F038 | memcpy_aligned | What it does | UNVERIFIED | 2026-10-21 15:56 | 4.4 | [8001F038.md](8001F038.md) |
| 0x8001F86C | FUN_8001F86C | FUN_8001F86C is a magic-value / signature test | UNVERIFIED | 2026-10-21 15:58 | 1.5 | [8001F86C.md](8001F86C.md) |
| 0x80026AC8 | init_struct_80060A20 | This is a parameter-initialisation routine that loads a fixed set of constants into a 17-byte global configuration block at 0x80060A20, plus two adjacent single | UNVERIFIED | 2026-10-21 16:01 | 2.9 | [80026AC8.md](80026AC8.md) |
| 0x80026B28 | FUN_80026B28 | This function is a two-phase state machine that appears to drive a countdown/progress sequence (state 1) followed by a button-confirmation prompt (state 2). | UNVERIFIED | 2026-10-21 16:17 | 16.5 | [80026B28.md](80026B28.md) |
| 0x8002CDF4 | FUN_8002CDF4 | What the function does (Confirmed): | UNVERIFIED | 2026-10-21 16:25 | 7.7 | [8002CDF4.md](8002CDF4.md) |
| 0x80014328 | FUN_80014328 | What the function does (Confirmed): | UNVERIFIED | 2026-10-21 16:42 | 17.0 | [80014328.md](80014328.md) |
| 0x8001F5E8 | load_bust2_entry | This function loads one entry from the BUST2.BIN asset table (confirmed by docs/ANSWER_KEY_STAGES.md and docs/BUST2_BIN.md). | UNVERIFIED | 2026-10-21 16:48 | 6.0 | [8001F5E8.md](8001F5E8.md) |
| 0x8001F6C0 | FUN_8001F6C0 | What it does (Guess): | UNVERIFIED | 2026-10-21 16:51 | 2.8 | [8001F6C0.md](8001F6C0.md) |
| 0x8002CFCC | FUN_8002CFCC | What it does: This function synchronises a 24-entry roster status table | UNVERIFIED | 2026-10-21 16:57 | 6.2 | [8002CFCC.md](8002CFCC.md) |
| 0x80038A30 | DisplayControl | What the function does (Confirmed structure, Guess purpose): | UNVERIFIED | 2026-10-21 17:08 | 11.0 | [80038A30.md](80038A30.md) |
| 0x80017998 | FUN_80017998 | What it does | UNVERIFIED | 2026-10-21 17:15 | 7.5 | [80017998.md](80017998.md) |
| 0x8001F69C | FUN_8001F69C | FUN_8001F69C is a zero-argument wrapper that: | UNVERIFIED | 2026-10-21 17:17 | 1.8 | [8001F69C.md](8001F69C.md) |
| 0x8002254C | FUN_8002254C | FUN_8002254C is a trampoline (a one-call wrapper) | UNVERIFIED | 2026-10-21 17:21 | 3.5 | [8002254C.md](8002254C.md) |
| 0x80031E50 | ? | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:22 | 1.9 | [80031E50.md](80031E50.md) |
| 0x80022578 | build_slot_list | This function walks a binary model-node tree in pre-order (visit node, then left child, then right child) and writes one slot entry (0x20 bytes) per node into a | UNVERIFIED | 2026-10-21 17:26 | 3.3 | [80022578.md](80022578.md) |
| 0x800227EC | FUN_800227EC | This is a small getter / accessor function | UNVERIFIED | 2026-10-21 17:28 | 2.6 | [800227EC.md](800227EC.md) |
| 0x8002CA20 | FUN_8002CA20 | What it does (Confirmed from the code): | UNVERIFIED | 2026-10-21 17:35 | 6.7 | [8002CA20.md](8002CA20.md) |
| 0x8003DDAC | FUN_8003DDAC | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:37 | 1.6 | [8003DDAC.md](8003DDAC.md) |
| 0x80017EB8 | FUN_80017EB8 | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:39 | 2.5 | [80017EB8.md](80017EB8.md) |
| 0x80019D18 | FUN_80019D18 | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:40 | 1.0 | [80019D18.md](80019D18.md) |
| 0x80023978 | FUN_80023978 | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:43 | 3.1 | [80023978.md](80023978.md) |
| 0x800126B8 | decode_clip | What it does (Confirmed): | UNVERIFIED | 2026-10-21 17:56 | 12.6 | [800126B8.md](800126B8.md) |
| 0x8001452C | FUN_8001452C | The function is a short setup / state-write wrapper: | UNVERIFIED | 2026-10-21 17:59 | 3.0 | [8001452C.md](8001452C.md) |
| 0x8001789C | FUN_8001789C | This is a short two-step dispatcher / initialiser: | UNVERIFIED | 2026-10-21 18:04 | 5.5 | [8001789C.md](8001789C.md) |
| 0x80022AB4 | FUN_80022AB4 | What it does (Guess, supported by Confirmed code structure): | UNVERIFIED | 2026-10-21 18:11 | 6.6 | [80022AB4.md](80022AB4.md) |
| 0x800358C8 | XA_Stop | This is the XA-audio stop routine | UNVERIFIED | 2026-10-21 18:15 | 3.9 | [800358C8.md](800358C8.md) |
| 0x800359A0 | FUN_800359A0 | This is a small parameter-builder + dispatcher | UNVERIFIED | 2026-10-21 18:18 | 2.6 | [800359A0.md](800359A0.md) |
| 0x80012140 | blend_between_clips | What it does (Guess, supported by project note "blend between clips"): | UNVERIFIED | 2026-10-21 18:37 | 19.1 | [80012140.md](80012140.md) |
| 0x800123E8 | clip_list_convert | What it does: | UNVERIFIED | 2026-10-21 18:39 | 2.3 | [800123E8.md](800123E8.md) |
| 0x80012490 | ? | Purpose (Guess, supported by project note): | UNVERIFIED | 2026-10-21 18:42 | 3.2 | [80012490.md](80012490.md) |
| 0x80012D34 | FUN_80012D34 | What it does: This is a recursive model-hierarchy traversal function for Bust a Groove 2 | UNVERIFIED | 2026-10-21 18:48 | 6.1 | [80012D34.md](80012D34.md) |
| 0x80012E7C | FUN_80012E7C | What it does (Confirmed): | UNVERIFIED | 2026-10-21 18:55 | 7.1 | [80012E7C.md](80012E7C.md) |
| 0x80013208 | FUN_80013208 | What it does | UNVERIFIED | 2026-10-21 19:01 | 5.5 | [80013208.md](80013208.md) |
| 0x8001337C | gte_transform_3vertices | What it does (Confirmed): | UNVERIFIED | 2026-10-21 19:15 | 14.1 | [8001337C.md](8001337C.md) |
| 0x80014564 | FUN_80014564 | FUN_80014564 is a one-line trampoline: it calls FUN_80014F54 and returns whatever that callee returns | UNVERIFIED | 2026-10-21 19:16 | 1.2 | [80014564.md](80014564.md) |
| 0x80014584 | FUN_80014584 | What it does (Confirmed from code): | UNVERIFIED | 2026-10-21 19:21 | 5.2 | [80014584.md](80014584.md) |
| 0x80016808 | FUN_80016808 | The function receives a pointer to a per-entity structure (the exact entity type is unknown) | UNVERIFIED | 2026-10-21 19:23 | 1.9 | [80016808.md](80016808.md) |
| 0x80022674 | init_score_display | The function builds and initialises a 3-digit numeric display widget (most likely a score counter, given the "000\0" default text and the Bust a Groove 2 contex | UNVERIFIED | 2026-10-21 19:28 | 4.2 | [80022674.md](80022674.md) |
| 0x800238C0 | FUN_800238C0 | What it does (partial – Confirmed for the visible portion): | UNVERIFIED | 2026-10-21 19:33 | 5.0 | [800238C0.md](800238C0.md) |
| 0x80023E90 | FUN_80023E90 | What it does (Confirmed): This is a retry wrapper | UNVERIFIED | 2026-10-21 19:35 | 2.7 | [80023E90.md](80023E90.md) |
| 0x80026D94 | FUN_80026D94 | What it does (Confirmed from code structure + Guess for semantics): | UNVERIFIED | 2026-10-21 19:52 | 16.3 | [80026D94.md](80026D94.md) |
| 0x8002788C | FUN_8002788C | This function creates a new game-object node and inserts it into a linked list (the "packet allocator" list at 0x80052E10). | UNVERIFIED | 2026-10-21 20:11 | 13.3 | [8002788C.md](8002788C.md) |
| 0x8002BB14 | ? | What it does (Confirmed): | UNVERIFIED | 2026-10-21 20:15 | 4.2 | [8002BB14.md](8002BB14.md) |
| 0x8002C7F0 | FUN_8002C7F0 | What it does (Guess, based on the code and project notes): | UNVERIFIED | 2026-10-21 20:26 | 10.9 | [8002C7F0.md](8002C7F0.md) |
| 0x8002C9CC | display_cleanup | This is a display-slot teardown routine | UNVERIFIED | 2026-10-21 20:28 | 2.5 | [8002C9CC.md](8002C9CC.md) |
| 0x8002CE88 | FUN_8002CE88 | What it does: This function reinitialises a roster (or queue) of up to 110 entries, starting from a caller-supplied index. | UNVERIFIED | 2026-10-21 20:34 | 5.8 | [8002CE88.md](8002CE88.md) |
| 0x8002CF88 | FUN_8002CF88 | What it does (Confirmed): | UNVERIFIED | 2026-10-21 20:38 | 3.4 | [8002CF88.md](8002CF88.md) |
| 0x80035CFC | ? | (see draft) | UNVERIFIED | 2026-10-21 20:49 | 11.7 | [80035CFC.md](80035CFC.md) |
| 0x8003E58C | deactivate_player_slot | The function releases / deactivates one player slot in a pool of up to 32 slots. | UNVERIFIED | 2026-10-21 20:57 | 7.2 | [8003E58C.md](8003E58C.md) |
| 0x8003F0EC | FUN_8003F0EC | What it does | UNVERIFIED | 2026-10-21 21:00 | 3.6 | [8003F0EC.md](8003F0EC.md) |
| 0x8003F19C | FUN_8003F19C | Purpose | UNVERIFIED | 2026-10-21 21:09 | 9.2 | [8003F19C.md](8003F19C.md) |
| 0x8003F3AC | FUN_8003F3AC | FUN_8003F3AC is a table-maintenance / compaction routine that operates on a small array of 8-byte records (a key + a value) | UNVERIFIED | 2026-10-21 21:23 | 13.9 | [8003F3AC.md](8003F3AC.md) |
| 0x800122E0 | FUN_800122E0 | What it does (Guess, based on register pattern and GTE usage): | UNVERIFIED | 2026-10-21 21:31 | 7.6 | [800122E0.md](800122E0.md) |
| 0x80012418 | extract_values | This function iterates over an array of pointers (length count) stored inside a large container struct | UNVERIFIED | 2026-10-21 21:34 | 2.8 | [80012418.md](80012418.md) |
| 0x800128CC | ? | What the function does (Guess, based on structure): | UNVERIFIED | 2026-10-21 21:43 | 9.7 | [800128CC.md](800128CC.md) |
| 0x800129DC | FUN_800129DC | What it does. | UNVERIFIED | 2026-10-21 21:51 | 7.8 | [800129DC.md](800129DC.md) |
| 0x80013430 | FUN_80013430 | What it does (Guess, strongly supported by structure): | UNVERIFIED | 2026-10-21 21:58 | 6.5 | [80013430.md](80013430.md) |
| 0x800135AC | ? | What it does (Guess, supported by project notes): | UNVERIFIED | 2026-10-21 22:01 | 3.6 | [800135AC.md](800135AC.md) |
| 0x80013FC4 | FUN_80013FC4 | What it does (Guess, supported by the code structure): | UNVERIFIED | 2026-10-21 22:05 | 3.7 | [80013FC4.md](80013FC4.md) |
| 0x800140EC | FUN_800140EC | What it does (Confirmed): | UNVERIFIED | 2026-10-21 22:07 | 2.3 | [800140EC.md](800140EC.md) |
| 0x800160D4 | FUN_800160D4 | This function initialises one roster (character) entry for the current stage. | UNVERIFIED | 2026-10-21 22:31 | 23.3 | [800160D4.md](800160D4.md) |
| 0x800199B8 | FUN_800199B8 | What it does (Guess, supported by code structure): | UNVERIFIED | 2026-10-21 23:25 | 14.9 | [800199B8.md](800199B8.md) |
| 0x8001BD10 | FUN_8001BD10 | What it does (Confirmed / Guess): | UNVERIFIED | 2026-10-21 23:43 | 17.7 | [8001BD10.md](8001BD10.md) |
| 0x8001BF8C | ? | (see draft) | UNVERIFIED | 2026-10-22 00:10 | 27.0 | [8001BF8C.md](8001BF8C.md) |
| 0x8001C2A8 | FUN_8001C2A8 | What the function does (Guess, supported by code structure): | UNVERIFIED | 2026-10-22 00:32 | 22.3 | [8001C2A8.md](8001C2A8.md) |
| 0x8001F278 | FUN_8001F278 | What it does. | UNVERIFIED | 2026-10-22 00:50 | 17.9 | [8001F278.md](8001F278.md) |
| 0x800223D8 | FUN_800223D8 | What it does (Guess, well-supported by the code): | UNVERIFIED | 2026-10-22 01:01 | 10.9 | [800223D8.md](800223D8.md) |
| 0x80022940 | FUN_80022940 | What it does (Confirmed by code, Guess on purpose): | UNVERIFIED | 2026-10-22 01:18 | 17.4 | [80022940.md](80022940.md) |
| 0x80022CD4 | FUN_80022CD4 | This is a GTE vertex-and-normal transform routine, a standard building block in PS1 3-D rendering. | UNVERIFIED | 2026-10-22 01:35 | 17.1 | [80022CD4.md](80022CD4.md) |
| 0x8002362C | FUN_8002362C | FUN_8002362C is a sequential resource-acquisition loop with no arguments | UNVERIFIED | 2026-10-22 01:45 | 9.4 | [8002362C.md](8002362C.md) |
| 0x800236C8 | FUN_800236C8 | What it does (Confirmed): | UNVERIFIED | 2026-10-22 01:48 | 3.4 | [800236C8.md](800236C8.md) |
| 0x80023DE8 | FUN_80023DE8 | What it does (Confirmed): This is a bounded retry/polling loop | UNVERIFIED | 2026-10-22 01:52 | 3.9 | [80023DE8.md](80023DE8.md) |
| 0x80023E3C | FUN_80023E3C | Purpose (Guess): This is a small retry / polling wrapper | UNVERIFIED | 2026-10-22 01:56 | 4.2 | [80023E3C.md](80023E3C.md) |
| 0x80027AB0 | ? | What it does (Confirmed): This is a pre-order binary-tree traversal | UNVERIFIED | 2026-10-22 02:02 | 6.2 | [80027AB0.md](80027AB0.md) |
| 0x80029C6C | FUN_80029C6C | What it does | UNVERIFIED | 2026-10-22 02:12 | 9.3 | [80029C6C.md](80029C6C.md) |
| 0x80029D4C | FUN_80029D4C | What it does (Confirmed): | UNVERIFIED | 2026-10-22 02:18 | 6.4 | [80029D4C.md](80029D4C.md) |
| 0x80029DBC | FUN_80029DBC | FUN_80029DBC is the tree-walking draw routine for Bust a Groove 2's model system | UNVERIFIED | 2026-10-22 02:33 | 14.4 | [80029DBC.md](80029DBC.md) |
| 0x80029F88 | FUN_80029F88 | FUN_80029F88 performs a pre-order traversal of a binary tree and counts the number of non-NULL nodes by incrementing a shared 32-bit counter. | UNVERIFIED | 2026-10-22 02:37 | 4.8 | [80029F88.md](80029F88.md) |
| 0x8002A00C | FUN_8002A00C | What it does | UNVERIFIED | 2026-10-22 02:58 | 20.5 | [8002A00C.md](8002A00C.md) |
| 0x8002A374 | FUN_8002A374 | What it does (Guess, supported by structure): | UNVERIFIED | 2026-10-22 03:09 | 11.4 | [8002A374.md](8002A374.md) |
| 0x8002BDE0 | ? | What it does (Guess, supported by the structure): | UNVERIFIED | 2026-10-22 03:17 | 7.5 | [8002BDE0.md](8002BDE0.md) |
| 0x8002D574 | FUN_8002D574 | What it does (Confirmed): | UNVERIFIED | 2026-10-22 03:23 | 6.3 | [8002D574.md](8002D574.md) |
| 0x80030704 | FUN_80030704 | This is an object-creation / initialisation routine for a large game object (≥ 0x154C bytes). | UNVERIFIED | 2026-10-22 03:45 | 21.6 | [80030704.md](80030704.md) |
| 0x80033188 | FUN_80033188 | What it does | UNVERIFIED | 2026-10-22 04:01 | 16.6 | [80033188.md](80033188.md) |
| 0x80038DDC | FUN_80038DDC | The function takes a mode (a0) and a value (a1) and performs a small amount of arithmetic on the value governed by four global configuration words: | UNVERIFIED | 2026-10-22 04:09 | 7.9 | [80038DDC.md](80038DDC.md) |
| 0x8003975C | FUN_8003975C | What it does (Guess, but strongly supported by the code structure): | UNVERIFIED | 2026-10-22 04:18 | 9.1 | [8003975C.md](8003975C.md) |
| 0x8003AB4C | FUN_8003AB4C | What it does | UNVERIFIED | 2026-10-22 04:30 | 12.0 | [8003AB4C.md](8003AB4C.md) |
| 0x8003F25C | FUN_8003F25C | FUN_8003F25C is a trivial setter / initialiser: | UNVERIFIED | 2026-10-22 04:32 | 1.6 | [8003F25C.md](8003F25C.md) |
| 0x8003F26C | FUN_8003F26C | What it does: Clears (writes zero to) a single 16-bit global at 0x8008B4C0 and returns | UNVERIFIED | 2026-10-22 04:33 | 1.6 | [8003F26C.md](8003F26C.md) |
| 0x800120CC | FUN_800120CC | What the function does (Guess, supported by structure): | UNVERIFIED | 2026-10-22 04:50 | 16.2 | [800120CC.md](800120CC.md) |
| 0x80012AE0 | FUN_80012AE0 | What it does (Guess, supported by the "root placement" label in MODEL_FORMAT.md): | UNVERIFIED | 2026-10-22 05:06 | 16.3 | [80012AE0.md](80012AE0.md) |
| 0x80014124 | FUN_80014124 | What it does. | UNVERIFIED | 2026-10-22 05:19 | 13.4 | [80014124.md](80014124.md) |
| 0x80014F54 | FUN_80014F54 | Purpose (Guess): This is a two-phase transition/animation driver for a 16-byte state value (likely a camera position, a transform, or a colour pair). | UNVERIFIED | 2026-10-22 05:43 | 23.9 | [80014F54.md](80014F54.md) |
| 0x80016830 | FUN_80016830 | This is the "director" update for Bust a Groove 2's competitive mode | UNVERIFIED | 2026-10-22 06:07 | 23.3 | [80016830.md](80016830.md) |
| 0x80016BA8 | FUN_80016BA8 | What it does (Guess, supported by notes): | UNVERIFIED | 2026-10-22 06:24 | 17.3 | [80016BA8.md](80016BA8.md) |
| 0x800177FC | ? | FUN_800177FC computes the midpoint (element-wise average) of two 3-component vectors that are derived from two global game objects stored at 0x80060E30 and 0x80 | UNVERIFIED | 2026-10-22 06:32 | 8.5 | [800177FC.md](800177FC.md) |
| 0x800178F0 | ? | FUN_800178F0 applies a uniform scale factor to two 3-component vectors stored in global RAM. | UNVERIFIED | 2026-10-22 06:38 | 6.0 | [800178F0.md](800178F0.md) |
| 0x80017DE8 | ? | What it does (Guess, supported by code structure): | UNVERIFIED | 2026-10-22 06:47 | 8.7 | [80017DE8.md](80017DE8.md) |
| 0x8001834C | FUN_8001834C | What it does: This is a conditional copy routine | UNVERIFIED | 2026-10-22 06:52 | 4.8 | [8001834C.md](8001834C.md) |
| 0x8001838C | FUN_8001838C | FUN_8001838C is a lazy-initialisation / cache-coherence helper for three 16-bit values | UNVERIFIED | 2026-10-22 06:59 | 7.3 | [8001838C.md](8001838C.md) |
| 0x80018434 | FUN_80018434 | What it does (Guess, supported by code structure): | UNVERIFIED | 2026-10-22 07:09 | 9.9 | [80018434.md](80018434.md) |
| 0x80018680 | FUN_80018680 | What it does (Confirmed by code): | UNVERIFIED | 2026-10-22 07:23 | 14.2 | [80018680.md](80018680.md) |
| 0x80019690 | FUN_80019690 | What it does | UNVERIFIED | 2026-10-22 07:43 | 19.8 | [80019690.md](80019690.md) |
| 0x80022BE4 | FUN_80022BE4 | This is a dual countdown-timer manager with three modes selected by the sign of a0: | UNVERIFIED | 2026-10-22 07:50 | 6.8 | [80022BE4.md](80022BE4.md) |
| 0x80023814 | FUN_80023814 | First-query result  Path taken  Second query?  Return | UNVERIFIED | 2026-10-22 08:01 | 10.8 | [80023814.md](80023814.md) |
| 0x80023C48 | FUN_80023C48 | FUN_80023C48 is a 256-byte XOR-checksum verifier. | UNVERIFIED | 2026-10-22 08:05 | 4.0 | [80023C48.md](80023C48.md) |
| 0x8002AA5C | FUN_8002AA5C | What it does | UNVERIFIED | 2026-10-22 08:16 | 11.5 | [8002AA5C.md](8002AA5C.md) |
| 0x8002BBB8 | FUN_8002BBB8 | What it does: This function prepares and submits a GPU draw operation for a single game object (likely a sprite or background element) | UNVERIFIED | 2026-10-22 08:34 | 17.2 | [8002BBB8.md](8002BBB8.md) |
| 0x8002D050 | FUN_8002D050 | This function assigns a dancer to a specific roster slot. | UNVERIFIED | 2026-10-22 08:49 | 15.6 | [8002D050.md](8002D050.md) |
| 0x8002D68C | ? | What it does: This function creates a single draw-object descriptor (40 bytes) for a scaled sprite or textured quad and inserts it at the head of a linked list  | UNVERIFIED | 2026-10-22 09:06 | 17.3 | [8002D68C.md](8002D68C.md) |
| 0x8002E064 | FUN_8002E064 | What it does (Guess, supported by structure): | UNVERIFIED | 2026-10-22 09:29 | 23.0 | [8002E064.md](8002E064.md) |
| 0x8002E96C | ? | (see draft) | UNVERIFIED | 2026-10-22 09:41 | 11.9 | [8002E96C.md](8002E96C.md) |
| 0x8002EFFC | FUN_8002EFFC | This function retrieves a 3-component position (three 16-bit values, likely X/Y/Z or X/Y/parallax) into the caller-supplied buffer dst. | UNVERIFIED | 2026-10-22 09:49 | 7.6 | [8002EFFC.md](8002EFFC.md) |
