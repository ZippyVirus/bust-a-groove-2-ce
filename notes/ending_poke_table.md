# Ending pointer poke table (USA, live RAM test)

Purpose: test the restored ending scripts in DuckStation without building a disc.
The US ending set-up (overlay #3, 0x80092450) writes the "no ending" script pointers.
We stop it at 0x80092708, right after those writes, and overwrite them with the
character's own pointers from the unused US tables at 0x80099EAC (table[t][character]).

How to use
1. Debugger: execution breakpoint at 80092708, then resume.
2. When it stops, read register s0 = winner's character number (row below).
3. Memory view: go to 801C9D88 and type the first line of bytes; go to 801C9E6C and type the second.
4. Remove the breakpoint and resume.

Expected without the XA patches: voice clips (tracks 32+) are refused by the US play function,
so the scene may be silent; slots 6-8 (host actions) are still ignored by the US update.

Bytes are in memory order (little-endian). A "poke" = writing a value straight into memory while the game runs.

Group A, 801C9D88 (Memory panel 001C9D88): slot 0 = MUSIC/VOICE LIST, then a separate zero variable, then slots 1, 2, 3 (meaning Unknown).
Group B, 801C9E6C (Memory panel 001C9E6C): slots 4, 5, 9 (meaning Unknown), then 6, 7 (host actions), 8 (probably a sound effect).
Slots 6-8 are ignored by the US update code until we re-add their loops.

```
 0 Heat
  801C9D88: 3C 60 09 80 00 00 00 00 AC 60 09 80 B4 60 09 80 44 61 09 80
  801C9E6C: E4 66 09 80 4C 68 09 80 B4 6A 09 80 BC 6A 09 80 94 6E 09 80 BC 72 09 80
 1 Strike
  801C9D88: B8 7E 09 80 00 00 00 00 18 7F 09 80 D8 74 09 80 20 7F 09 80
  801C9E6C: A0 84 09 80 08 86 09 80 30 88 09 80 38 88 09 80 70 92 09 80 98 95 09 80
 2 Comet
  801C9D88: C4 16 1E 80 00 00 00 00 1C 17 1E 80 24 17 1E 80 B4 17 1E 80
  801C9E6C: 34 1C 1E 80 B4 1D 1E 80 1C 20 1E 80 24 20 1E 80 0C 23 1E 80 34 25 1E 80
 3 Tsutomu
  801C9D88: 0C 03 1D 80 00 00 00 00 64 03 1D 80 AC FB 1C 80 6C 03 1D 80
  801C9E6C: CC 07 1D 80 1C 09 1D 80 04 0B 1D 80 0C 0B 1D 80 84 11 1D 80 44 14 1D 80
 4 Kelly
  801C9D88: 70 45 1E 80 00 00 00 00 C8 45 1E 80 D0 45 1E 80 60 46 1E 80
  801C9E6C: F0 4A 1E 80 58 4C 1E 80 48 4E 1E 80 50 4E 1E 80 70 55 1E 80 68 59 1E 80
 5 Shorty
  801C9D88: 30 64 1E 80 00 00 00 00 98 64 1E 80 B8 5B 1E 80 A0 64 1E 80
  801C9E6C: A0 69 1E 80 50 6B 1E 80 B8 6D 1E 80 C0 6D 1E 80 58 73 1E 80 18 77 1E 80
 6 Pander
  801C9D88: 78 5A 1E 80 00 00 00 00 88 5A 1E 80 90 5A 1E 80 CC 5A 1E 80
  801C9E6C: DC 5A 1E 80 24 5B 1E 80 94 5B 1E 80 9C 5B 1E 80 A4 5B 1E 80 AC 5B 1E 80
 7 Kitty-N
  801C9D88: F0 09 1D 80 00 00 00 00 58 0A 1D 80 30 00 1D 80 60 0A 1D 80
  801C9E6C: F0 0F 1D 80 40 11 1D 80 B0 13 1D 80 B8 13 1D 80 A8 18 1D 80 68 1B 1D 80
 8 Hiro
  801C9D88: D0 2C 1E 80 00 00 00 00 28 2D 1E 80 30 2D 1E 80 C0 2D 1E 80
  801C9E6C: 10 32 1E 80 78 33 1E 80 78 35 1E 80 80 35 1E 80 90 3A 1E 80 58 3D 1E 80
 9 Bi-O
  801C9D88: 40 00 1D 80 00 00 00 00 A8 00 1D 80 B0 00 1D 80 40 01 1D 80
  801C9E6C: 80 06 1D 80 D0 07 1D 80 E8 09 1D 80 F0 09 1D 80 20 10 1D 80 F0 13 1D 80
10 Capoeira
  801C9D88: D8 71 1D 80 00 00 00 00 30 72 1D 80 38 72 1D 80 C8 72 1D 80
  801C9E6C: D8 76 1D 80 88 78 1D 80 18 7B 1D 80 20 7B 1D 80 50 81 1D 80 60 85 1D 80
11 Robo-Z
  801C9D88: F0 87 1D 80 00 00 00 00 10 88 1D 80 A4 85 1D 80 18 88 1D 80
  801C9E6C: 38 89 1D 80 28 8A 1D 80 18 8B 1D 80 20 8B 1D 80 70 8D 1D 80 A0 8F 1D 80
12 hidden 12
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
13 hidden 13
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
14 hidden 14
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
15 hidden 15
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
16 hidden 16
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
17 hidden 17
  801C9D88: 5C 91 1D 80 00 00 00 00 6C 91 1D 80 74 91 1D 80 8C 91 1D 80
  801C9E6C: 9C 91 1D 80 14 92 1D 80 9C 92 1D 80 A4 92 1D 80 AC 92 1D 80 B4 92 1D 80
```
