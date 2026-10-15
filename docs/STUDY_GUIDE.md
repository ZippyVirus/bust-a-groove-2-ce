# Study Guide: Ghidra · PS1 · Bust a Groove 2

Short version. One idea per line. For the full glossary, see LEARNING.md.

---

## 1. Ghidra

**What it is:** a free tool that turns a game's machine code into readable assembly, and lets you take notes on it.

| Thing you see | Meaning |
|---|---|
| `FUN_8003564c` | a **function** Ghidra found, named by its start address (FUN = function) |
| `LAB_80038280` | a **label**: a spot some code jumps to (LAB = label) |
| `DAT_...` | a piece of **data** Ghidra noticed being used |
| `s_...` | a **string** (text) |
| `XREF[1]: 8003828c(j)` | **cross-reference**: "1 place uses this; it's at `8003828c`, and it's a jump" |
| `_nop` | an underscore marks a **delay-slot** instruction (runs right after a branch) |

**XREF letters:** `(c)` call · `(j)` jump · `(R)` reads it · `(W)` writes it · `(*)` points to it

**Ghidra's notes vs. the game:** `FUN_`, `LAB_`, `DAT_`, XREFs, comments and bookmarks are **Ghidra's notes**, saved in your Ghidra project. The game only contains bytes. An XREF is a reverse index Ghidra builds: the code says "I jump *to* X"; Ghidra works out "X is reached *from* here." If Ghidra never found the code that uses something, the XREF will be missing.

**Listing columns:** black `80035680` = the **address** (where) · blue `00 00 25 8e` = the **bytes** (what's actually in the game) · to the right = the **instruction** Ghidra decoded from them.

**Code vs. data trap:** any bytes can be disassembled, but that doesn't make them code. Pressing **D** on the text `\XA\BUST2_01.XA` gives instructions that look valid but are just letters. Only disassemble where code is known to be: the entry point, a call target, or an XREF from code.

**Auto-analysis** (Analysis → Auto Analyze) follows code from what's already known, creates `FUN_`/`LAB_`/XREFs, and finds strings. It needed a starting point first (our **D** at the entry). It can miss code that's only reached through tables of addresses.

| Key | Action |
|---|---|
| **G** | go to an address |
| **D** | disassemble (treat these bytes as code) |
| **P** | make a pointer (treat these 4 bytes as an address) |
| **L** | rename / label |
| **;** | add a comment |
| **Ctrl+D** | bookmark |
| **Ctrl+S** | save |

**Our import settings:** Raw Binary · `MIPS:LE:32:default:default` · base `80010000` · file offset `0x800` · length `0x4E800`

**Rule:** Ghidra's guesses are *likely*, not *confirmed*. Check anything that looks odd.

---

## 2. PS1 architecture (only what we've used)

**Chips**

| Chip | Job |
|---|---|
| **CPU**, a MIPS R3000A at 33.9 MHz | runs the game code; everything in Ghidra is CPU code |
| **GPU** | draws; takes commands from the CPU |
| **SPU** | sound |
| **CD drive** | reads the disc; can play one XA channel and skip the rest |

**Memory:** 2 MB of RAM, at addresses `80000000`–`801FFFFF`.

**Little-endian:** a 4-byte number is stored with its smallest byte first. Read the bytes backwards:
`3c 0e 01 80` → `0x80010e3c`

**`0x`** means "hexadecimal follows". `0x10` = 16. Ghidra usually leaves it off addresses.

### Data sizes
| Name | Size | Load / store | BAG2 example |
|---|---|---|---|
| byte | 1 byte | `lb` / `sb` | one letter of `BUST2_01.XA` |
| halfword | 2 bytes | `lh` / `sh` | — |
| **word** | **4 bytes** | `lw` / `sw` | a pointer, or one instruction |

"Word" = the CPU's natural size. Registers, addresses and instructions are all one word.

### Registers: 32 boxes
The CPU has **32 boxes** (registers). Each holds **one number** (one word). Most instructions just put a number into a box.
- `zero` always contains 0.
- `a0`-`a3` hold a function's **inputs**; `v0` holds its **result**; `ra` holds the **return address**; `sp` points to the stack.
- **The box being filled comes first:** in `addiu t0, v0, 4`, `t0` gets the result.

### What an instruction really is
4 bytes, used as a **form with fixed boxes**. The CPU reads the numbers and looks them up; the text is Ghidra's translation.
```
00 00 25 8e  →  0x8E250000  →  100011 10001 00101 0000000000000000
                               op=35  rs=17 rt=5  offset=0
                               lw     s1    a1    0      = lw a1, 0(s1)
```
Instructions are tiny steps. There's no "load BUST2". Meaning comes from what's in the registers.

### Constants (immediates)
A **constant** is a number written **inside the instruction itself**, like a literal in Python (the `4` in `x + 4`).
- `addiu t0, v0, 4`: `4` is a constant; `v0` is "whatever is in the box".
- A constant fits in only **16 bits (4 hex digits)**, because that's all the room left in the instruction's form.
- Changing a constant means editing **instruction bytes**; changing a value in memory means editing **data**.

### Building a big number: `lui` + `addiu`
A box holds 8 hex digits, but an instruction can only carry 4. So it takes **two instructions**:
```
lui   s1, 0x8005       s1 = [8005 0000]   front half written, back half zero
addiu s1, s1, 0x6B78   s1 = [8005 6B78]   back half added → one complete number
```
The halves mean **nothing** afterwards. It's just how the number gets in, like reading out a phone number in two chunks.
- If the `addiu` number is **negative** (any back half of `0x8000` or more counts as negative), the `lui` value is 1 higher than the real front half: `lui 0x8006` + `addiu -0x1D20` = `0x8005E2E0`.

### Worked example: watching the boxes (BAG2 `8003567C`)
| Instruction | v1 | s1 | s0 | a1 |
|---|---|---|---|---|
| `lui v1, 0x8005` | **80050000** | ? | ? | ? |
| `addiu s1, v1, 0x6B78` | 80050000 | **80056B78** | ? | ? |
| `li s0, 3` | 80050000 | 80056B78 | **3** | ? |
| `lw a1, 0(s1)` | 80050000 | 80056B78 | 3 | **80010E3C** |

At the end, s1 = XA table address, s0 = loop counter, a1 = address of `\XA\BUST2_01.XA`.

### MIPS instructions we've met
Only the ones that came up in BAG2 code so far. This list grows as we go.

**Putting numbers in registers**
| Instruction | Meaning | Python-ish | Seen at |
|---|---|---|---|
| `lui r, X` | load upper: put X in the top 16 bits | `r = X << 16` | `80038270` |
| `addiu r, s, N` | add a constant | `r = s + N` | `80038274` |
| `li r, N` | load a small number. Nickname for `addiu r, zero, N` | `r = N` | `80038294` |
| `move r, s` | copy. Nickname for `addu r, s, zero` | `r = s` | |

`li` and `move` aren't real MIPS instructions. They're names Ghidra uses so the code reads more easily.

**Math**
| Instruction | Meaning | Python-ish | Seen at |
|---|---|---|---|
| `addu r, a, b` | add two registers | `r = a + b` | `800382B0` |
| `subu r, a, b` | subtract | `r = a - b` | `800382DC` |
| `or r, a, b` | bitwise OR | `r = a \| b` | `800382BC` |

**Memory** (the only way to touch RAM)
| Instruction | Meaning | Python-ish | Seen at |
|---|---|---|---|
| `lw r, N(s)` | **load** a 4-byte word | `r = mem[s+N]` | `80035680` |
| `sw r, N(s)` | **store** a 4-byte word | `mem[s+N] = r` | `80038280` |
| `sb r, N(s)` | store 1 byte | `mem8[s+N] = r` | `800356D8` |

**Comparing and deciding**
| Instruction | Meaning | Python-ish | Seen at |
|---|---|---|---|
| `sltu r, a, b` | set if less than | `r = 1 if a < b else 0` | `80038288` |
| `bne a, b, L` | branch if not equal | `if a != b: goto L` | `8003828C` |
| `beq a, b, L` | branch if equal | `if a == b: goto L` | `80035668` |
| `bgez a, L` | branch if ≥ 0 | `if a >= 0: goto L` | `800356B8` |

**Functions**
| Instruction | Meaning | Python-ish | Seen at |
|---|---|---|---|
| `jal F` | call function F (saves the return spot in `ra`) | `F()` | `800382FC` |
| `jalr r` | call the function whose address is in box r | `r()` | |
| `jr ra` | return to the caller | `return` | `800356F0` |
| `nop` | do nothing (often fills a delay slot) | `pass` | `80038290` |

**Patterns to recognise**
- `lui` + `addiu`: building one 32-bit address.
- `label: ... bne/beq ... label`: a loop.
- `addiu sp,sp,-N` + `sw ra,...` at a function start, and `lw ra,...` + `jr ra` at its end: setting up and tearing down a function.
- `v0` usually holds a function's **return value**; `a0`-`a3` hold its first 4 **arguments**.

**Boot order:** BIOS → reads `SYSTEM.CNF` → loads the executable → jumps to its **entry point**.

**XA audio:** up to 8 tracks woven together in one file (one sector each, in turn). The game picks **(file, channel)**.

**No text mode:** the GPU only draws pixels, sprites and polygons. "Print on screen" needs a font image plus GPU commands every frame, which compiles to hundreds of instructions. The BIOS has a `printf` (function `0x3F` via address `0xA0`), but it only goes to a debug log.

### Example: BIOS hello world (8 instructions)
```
lui   a0, 0x8001      ┐ a0 = address of the text
addiu a0, a0, 0x28    ┘
li    t1, 0x3F        t1 = BIOS function number (printf)
li    t0, 0xA0        t0 = BIOS entry address
jalr  t0              call it
nop                   (delay slot)
j     self            loop forever
nop
.text "Hello, world!\n" 00
```
Hand-assembled, not yet run in an emulator.

---

## 3. Bust a Groove 2 (USA): our map

**Disc**

| File | What it is |
|---|---|
| `SLUS_011.59` | the program (USA) |
| `BUST2.BIN` | all the game data, packed (header `DF2_`, 501 entries) |
| `XA\BUST2_01..04.XA` | music: 4 files × 8 channels |
| `XA\BUST2E01..24.XA` | cut endings (same on both discs; the US program never names them) |
| `STR\BUST2_OP.STR` | opening movie |

**Key addresses (USA)**

| Address | What | Status |
|---|---|---|
| `80038270` | entry point: the first instruction that runs | confirmed |
| `80038280` | loop clearing global variables to 0 (BSS) | confirmed |
| `8001E840` | the function startup calls next, probably `main()` | likely |
| `80010e3c` | text `\XA\BUST2_01.XA;1` | confirmed |
| `80056b78` | table of 4 pointers to the XA file names | confirmed |
| `8003564c` | function that looks up the 4 XA files at startup | likely |

**Music slots that matter for the JP/EN option**

| Character | English (plays now) | Japanese (on disc, unused?) |
|---|---|---|
| Comet | file 01 ch 2 | file 03 ch 2 |
| Kelly | file 01 ch 4 | file 03 ch 4 |
| Shorty | file 01 ch 5 | file 03 ch 5 |
| Kitty-N | file 01 ch 7 | file 03 ch 7 |

**Where we are:** name → pointer table → *next: the code that reads the table → the song table*.
