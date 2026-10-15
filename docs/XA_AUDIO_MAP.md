# XA_AUDIO_MAP.md: what each XA channel contains (USA and JPN discs)

Content IDs come from the user listening to decoded channels (tools/xa_split.py). Identity and region facts come from comparing per-channel audio-payload MD5s between discs.

Tags: **ear** = user identified by listening. **hash** = byte-identical audio (Confirmed). **Likely** / **Unknown** as usual. "empty" = the channel has no audio sectors.

## Side-by-side map
| Slot | USA | JPN | Same audio? |
|---|---|---|---|
| 01 ch0 | Heat's Theme | Heat's Theme | yes (hash) |
| 01 ch1 | Strike's Theme | Strike's Theme | yes |
| 01 ch2 | Comet's Theme (US) | Comet's Theme (JP) | no |
| 01 ch3 | Tsutomu's Theme | Tsutomu's Theme | yes |
| 01 ch4 | Kelly's Theme (US English) | Kelly's Theme (JP) | no |
| 01 ch5 | Shorty's Theme (US English) | Shorty's Theme (JP) | no |
| 01 ch6 | Pander's Theme | Pander's Theme | yes |
| 01 ch7 | Kitty-N's Theme (US English) | Kitty-N's Theme (JP) | no |
| 02 ch0 | Hiro's Theme | Hiro's Theme | yes |
| 02 ch1 | Bi-O's Theme | Bi-O's Theme | yes |
| 02 ch2 | Capoeira's Theme | Capoeira's Theme | yes |
| 02 ch3 | Robo-Z's Theme | Robo-Z's Theme | yes |
| 02 ch4 | Title Theme 1 ("Yeah, reaching out...") US announcer | JP announcer version | no (both 264.5 s) |
| 02 ch5 | Title Theme 2 ("Yoho...") US | JP version | no (264.5 s) |
| 02 ch6 | Character Select 1 ("Hey hey hey...") US | JP version | no (264.5 s) |
| 02 ch7 | Character Select (instrumental?) | same | yes |
| 03 ch0 | Fever Time | Fever Time | yes |
| 03 ch1, ch3, ch6 | Fever Time (copies) | empty | n/a |
| 03 ch2 | Comet's Theme (JP) | empty | = JPN 01/2 |
| 03 ch4 | Kelly's Theme (JP) | empty | = JPN 01/4 |
| 03 ch5 | Shorty's Theme (JP) | empty | = JPN 01/5 |
| 03 ch7 | Kitty-N's Theme (JP) | empty | = JPN 01/7 |
| 04 ch0-3 | Fever Time (copies) | empty | n/a |
| 04 ch4 | Fever Time (copy) | Fever Time | yes |
| 04 ch5 | Fever Time (copy) | empty | n/a |
| 04 ch6 | Announcer: "Bust a Groove 2" (7.6 s). User hears it as the JP announcer's voice | JP announcer: "Bust a Move 2..." (10.0 s) | no |
| 04 ch7 | Credits Theme (177 s) | Credits Theme | yes |

## Notes
- **Fever Time:** every Fever Time slot on both discs is the same 44.4 s recording (hash). USA fills 10 slots with it; JPN uses 2 (03/0, 04/4) and leaves the rest empty.
- **US relocation of JP themes:** the four JP vocal themes moved from 01 to 03, keeping their channel numbers. User hypothesis: keeping the channel meant only the file number had to change. Whether the US exe ever plays 03 ch2/4/5/7 is Unknown (needs code or emulator).
- **USA 04 ch6:** the user hears the JP announcer saying the US title. Whether the US game plays this clip is Unknown. "Unused" is not established.

## BUST2E01-E24: cut character endings (Likely)
- All 24 files are **byte-identical** between USA and JPN (hash).
- Only the JPN exe names them; the USA exe contains no `BUST2E` string. This is consistent with the USA release removing the "Dancing Heroes" endings (host James Suneoka) while leaving the audio on the disc.
- They hold **103 clips across 24 files**. Odd-numbered E01-E17 have 7 channels (0-5, 7); even-numbered E02-E18 have 3-4; E19-E24 have 1-4. Clips are 7-59 s. So far the user has listened to ch0 of each file only.
- "E" = Epilogue/Ending is the user's interpretation. Plausible, not confirmed.
- Not yet known: which clips belong to which character, and whether the ending scene data still exists in USA BUST2.BIN.
