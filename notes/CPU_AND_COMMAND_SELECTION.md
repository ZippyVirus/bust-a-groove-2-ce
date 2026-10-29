# Campaign CPU skill and battle command selection

2026-10-25. Static research against live BAG2CE_Studio and current candidate
files. No disc code, assets, emulator state or memory card changed. Only a
function name/comment and research annotations were added. No new runtime test.

## CPU skill

Main8001FE24, now Campaign_InitNewRun, is called by Title and Options at
80099A80 (decomp/options/raw/studio/8009996C.json). It writes0 to the skill byte
8005FB51 at8001FE80. Game Flow's GameFlow_FinishMatch80096A94 adds10 on a
nonfinal campaign victory (read80096C20, write80096C2C), before advancing the
route. The retry branch does not decrement it. Thus ordinary progression gives
L=0,10,20,... per victories, independent of the randomized opponent identity.
Demo initialization8001E7B4 sets90 instead and is not the campaign start value.

Cpu_AdvanceCommandInput80099DC0 picks a random timing-pattern variant according
to the command length. Once for each elapsed game frame, it can set the entered
step count to-1 with rand()%((L+50)*8)<1. Higher L reduces this failure hazard.
This is a per-frame hazard, not the miss probability of a whole move.

Match_UpdateFrame8009A058's CPU judgement chooses ordinary timing when
rand()%((L>>2)+90)<71, otherwise Just timing. Assuming approximately uniform
random remainders, the conditional Just chance is about21.1% atL0 and33.6% atL70.
This applies after the CPU completed the preliminary sequence, before possible
attack substitution. It also gates responses to incoming attacks with
rand()%200<L+60 and spontaneous attacks in both-dancer sections with a1-in32
gate followed by rand()%90<L+30, subject to stock and other conditions.
The dodge/counter choice uses another thresholdL+50 against rand()%280.
There are character-specific exceptions, including a Pander condition; these
generic formulas alone do not predict an opponent's full match result.

## Just Commands and command tiers are separate inputs

The user's Just Command observation matches the code:

1. Match_UpdateFrame accepts a recognized input inside the Good timing window.
2. If abs(timing_offset)<=g_JudgeWindowPerfect it sets MatchSide.perfect(+2B)
   and increments g_PerfectCount. Chart_Load8009999C initializes the narrow
   window to1 game frame and the Good window to5.
3. The Practice results code (match_end_vs_practice.c:834) uses g_PerfectCount /
   g_JustCommandTotal for JUST COMMAND RATE, linking this flag to that term.
4. At the end of a recognized dance command, perfect is copied to
   last_perfect(+1A). Command_SelectNext reads last_perfect XOR1 as the chain
   column. Just=1 selects stored column0; non-Just=0 selects column1.

Score_UpdateTier800986A8 computes a separate per-side level0..4 at
8005FC34+side*0x32. Its four thresholds are floor(T*N/256), where
T={4500,9300,14100,18900} and N=chart total beats minus intro beats.
At N256 these are the literal four values. This tier is score-based, not the
campaign CPU skill byte. Both human and CPU sides use their own score tier.

## What prompt is given next

Chart_Load builds the music beat times and section cursor. Match_UpdateFrame
reads chart words: type0=rest,1=P1 solo,2=P2 solo,3=both; low byte=section beats.
Attack/turn-steal logic can alter which side owns a solo section. At a new
section and after a judged bar it calls Command_SelectNext80099280.

During BOTH-dancer sections:

- If there is no preceding normal command, start IDs by tier0..4 are
  {1,5,11,17,23}, read from8004ED8C.
- Otherwise Cmd_BothTurnPairTable8009EC98 selects the next ID using
  previous judged command and (last_perfect XOR1).
- Candidate bytes confirm ID1 goes to2 either way. From ID2, a Just goes to7,
  while a successful non-Just goes to3. Many entries have identical columns,
  so not every Just visibly branches. Some chain endpoints choose ID0.
- A miss is recorded as a separate miss-chain ID; the next normal selection
  restarts from the current score tier rather than treating the miss as Just.

During SOLO sections:

- Cmd_OwnTurnForcedTable8009ECBE first continues an existing special chain.
- Otherwise section beats remaining choose a band: <6=single,6..9=pair,
  10..13=single,14..17=four-chain,>=18=single. At normal bar-aligned lengths,
  4/8/12/16 remaining beats mean single/pair/single/four-chain.
- The candidate groups at8004ED94/9C/A4 are {50,51,52},
  {53,55,57,59,61,63}, and {65,69,73,77}; continuations fill out IDs50..80.
  Score tier and used-command flags pick among them. The long-chain used flag
  writer has an existing quirk documented in match_update_frame.c; do not
  claim repetition is universally prevented.
- Command_SelectNext itself makes no random-number calls. Its choice follows
  chart state, tier, prior result/Just flag and special flags. CPU judgement
  and other upstream events can still make full matches vary.

## From command ID to arrows/buttons and animation

Command_SelectNext resolves the ID through per-character, per-command-mode,
per-side pointers at8004EDCC (IDs<50) or8004F00C (IDs>=50, indexID-50).
These point into character overlay data. Each actual sequence is a
zero-terminated list of16-bit PS1 button masks, final input stored first.
Normal/Mix/Easy select different sequence lists, independently of CPU skill.

Hud_DrawCommandRow800981D4 draws element0 rightmost, then works leftward.
Thus the player reads the sequence left to right even though storage is
reversed. Match_UpdateFrame draws a row for each currently dancing side;
both-dancer sections can display both rows, not one shared row.
PadJudge_ReadBar80011C3C checks preliminary input; PadJudge_FinishBar80011F00
and its recognizer80011A04 finalize the command and timing near beat4 of the
bar. The recognizer also considers attack/dodge commands. The judged command
then drives the next animation clip, scoring, Just flag and subsequent prompt.

## Historical note correction

notes/FRIDA_MOVES.md section2/3 previously described IDs1..42 as solo/per-turn
and50..80 as both-dance, and described a single shared BAG2 command line.
The live selector branches, candidate tables and HUD calls establish the
opposite section mapping and separate per-side rows. Its exported command
strings remain useful; those section labels should not be used as evidence.

Primary readable sources:

- decomp/game_flow/readable/game_flow/flow_pause_sound_gauge.c
- decomp/game_flow/readable/game_flow/match_end_vs_practice.c
- decomp/game_flow/readable/game_flow/match_update_frame.c
- decomp/options/raw/studio/8009996C.json

Live Ghidra decompilations additionally checked Main8001FE24,8001E7B4,
80011C3C,80011F00,80011A04 and Game Flow80099280. Xrefs8005FB51 checked in
Main and Game Flow. Function names remain research labels, not original symbols.
