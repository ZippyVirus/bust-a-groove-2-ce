# Follow-up: reported bottom-half icon cutoff, 2026-10-25

User reports that a character icon on the One Player versus/loading screen
was cut off at the bottom half; previously the branches looked corrupted.
Treat this report as unresolved, not disproven by the checks below.

Verified before restarting emulation: candidate was mounted, and RAM at
80034868 held 0580023cff694224, the current icon-height lookup targeting
800569FF. Candidate files contain the same bytes. The published snapshot
still has the older lookup, but the mounted path was candidate.

Cold-boot ordinary ONE PLAYER with Robo-Z Gold reproduced a complete Kitty-N
icon through loading steps 5,7,9,10 and reached gameplay. Images/logs are
obj11_loader*.png, obj11_gameplay.png, obj11_watch.json and obj11_tools.json.

Broader layout probes changed RAM only, not the card or disc: reveal all 17
route nodes and set cleared count to 8 to exercise later-stage connectors;
then exercise completed-node question marks; then use native IDs 0..11,
secret IDs, Frida route 19 and Hamm route 20. The inspected captures
full_route_visible.png, completed_route_visible.png and all_icon_cases.png
show complete icons and connectors. These are synthetic rendering checks,
not evidence of playing through nine campaign stages. full_route_before.png
is an early black frame and is not a successful rendering check.

No new cause was established, no game code/assets were changed and no disc
was rebuilt. Do not claim this report was fixed. A screenshot of the reported
cutoff and the affected opponent/stage would distinguish the remaining case.
Cold-boot candidate again after the RAM probes to clear the temporary route
and stage-count changes, leaving Robo-Z at character select.
