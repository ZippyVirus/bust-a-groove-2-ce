# LEARNING.md: Bust a Groove 2 CE study guide

A running glossary for someone coming from high-level programming (Python and similar). Each term has:
- **What it is:** a plain definition.
- **High-level analogy:** something you already know.
- **Where we saw it:** the real example from this project.

Terms are added as we meet them, not before.

---

## 1. Files and data

### Binary file
- **What it is:** a file of raw bytes, not text. Its meaning depends entirely on the program reading it.
- **High-level analogy:** a pickle file or a `.zip`. Opening it in Notepad shows garbage, but the right reader understands it.
- **Where we saw it:** `BUST2.BIN`, `SLUS_011.59`, the `.XA` files.

### Hexadecimal (hex), `0x`
- **What it is:** base-16 numbers (digits 0-9 and A-F). The `0x` prefix marks a hex number. One byte is always exactly two hex digits (`00`-`FF`), which is why it's used everywhere in low-level work.
- **High-level analogy:** `hex(255)` → `'0xff'` in Python.
- **Other spellings:** Ghidra often drops the `0x` where everything is hex (address and byte columns), and sometimes writes a trailing `h` instead: `F3h` = `0xF3` = 243. Careful: `10` and `0x10` are different numbers (ten vs sixteen).
- **Where we saw it:** addresses like `0x80010000`, sizes like `0x4E800`.

### Offset
- **What it is:** a position counted in bytes from the start of something.
- **High-level analogy:** a list index, `data[0x800]`.
- **Where we saw it:** the executable's code starts at file offset `0x800`.

### Header
- **What it is:** a fixed-layout block at the start of a file that describes the rest of it.
- **High-level analogy:** the column names at the top of a CSV, or HTTP headers before the page body.
- **Where we saw it:** the 2048-byte PS-X EXE header, which holds the entry point, load address and code size.

### Magic number
- **What it is:** a few fixed bytes at the start of a file that identify its format. More reliable than the file extension.
- **High-level analogy:** checking `type(x)` instead of trusting the variable's name.
- **Where we saw it:** `PS-X EXE` (executable), `DF2_` (BUST2.BIN archive), `DFS_`, `DBI_`, `BPE_` (entries inside it).

### Archive / table of contents
- **What it is:** one big file holding many smaller files, plus a list of where each one starts and how big it is.
- **High-level analogy:** a `.zip`, or a list of `(start, length)` tuples pointing into one big `bytes` object.
- **Where we saw it:** `BUST2.BIN` = `"DF2_"`, count, then `(offset, size)` pairs. 501 entries in USA, 467 in JPN.

### Alignment / padding
- **What it is:** starting data only at multiples of some size, and filling the gap with unused bytes.
- **High-level analogy:** rounding up to the next multiple: `(x + 2047) // 2048 * 2048`.
- **Where we saw it:** every BUST2.BIN entry starts on a 2048-byte (one CD sector) boundary.

### Endianness (little-endian / big-endian)
- **What it is:** the order a multi-byte number is stored in. **Little-endian** stores the *least* significant byte first.
- **High-level analogy:** `int.from_bytes(b, 'little')` vs `int.from_bytes(b, 'big')`.
- **Where we saw it:** header bytes `70 82 03 80` = `0x80038270` (read backwards). The PS1 is little-endian, hence `MIPS:LE` in Ghidra.
- **Also seen (2026-10-14):** stage table slot 1 = bytes `F3 00` at `8005695A`/`8005695B` = `0x00F3` = 243. A leading `00` changes nothing, but `F3 01` would be `0x01F3` = 499, so always read both bytes.

### Hash / checksum (MD5, SHA256)
- **What it is:** a short fingerprint of data. Identical data always gives an identical hash; any difference changes it.
- **High-level analogy:** `hashlib.md5(data).hexdigest()`.
- **Where we saw it:** proving the BUST2E files are byte-identical across regions, and that 10 "Fever Time" slots are one recording. Stronger than "sounds the same".

---

## 2. The PlayStation disc

### Sector
- **What it is:** the smallest unit a CD is read in, normally 2048 bytes of user data (2352 raw).
- **High-level analogy:** a page in a book; the drive reads whole pages, never half of one.
- **Where we saw it:** `.bin` images are 2352-byte raw sectors; dumpsxiso wrote XA files as 2336-byte sectors.

### Disc image (`.bin` / `.cue`)
- **What it is:** a byte-for-byte copy of a disc. The `.cue` is a small text file describing its tracks.
- **High-level analogy:** a `.iso` you mount as a virtual drive.
- **Where we saw it:** each region's disc is one MODE2/2352 data track, with no CD audio tracks.

### Filesystem (ISO 9660) and 8.3 names
- **What it is:** the directory structure on a CD. Names are limited to 8 characters, a dot, then 3.
- **High-level analogy:** folders on your drive, with strict name rules.
- **Where we saw it:** product code SLUS-01159 squeezed into `SLUS_011.59`.

### SYSTEM.CNF
- **What it is:** the text file the PS1 BIOS reads first to find which program to boot.
- **High-level analogy:** a `main.py` entry declared in a config, like `package.json`'s `"main"`.
- **Where we saw it:** `BOOT = cdrom:\SLUS_011.59;1`.

### XA audio, channel, interleaving
- **What it is:** XA is compressed audio streamed from the disc while the game runs. One XA file **interleaves** up to 8 **channels**, one sector each in rotation; the drive keeps one channel and skips the rest.
- **Why 8:** the drive reads 150 sectors/s at 2x speed; one 37.8 kHz stereo stream needs 18.75 sectors/s; 150 ÷ 18.75 = 8.
- **High-level analogy:** 8 songs dealt out like cards: card 1 to song 0, card 2 to song 1, and so on.
- **Where we saw it:** each BUST2_0x.XA holds 8 slots. The game picks a sound by (file, channel). VLC plays all 8 jumbled together.

### Stripping data vs. unused data
- **What it is:** content can be **removed** from a disc, or just **disconnected** (still on the disc, but no code points to it).
- **High-level analogy:** deleting a function vs. leaving it in the file but never calling it.
- **Where we saw it:** BUST2E01-24 (cut endings) are still on the US disc but no longer named by the US exe.

---

## 3. Executables and memory

### Executable
- **What it is:** the program file, made of machine code plus data, loaded into RAM and run.
- **High-level analogy:** a compiled `.exe`. No source code, just what the compiler produced.
- **Where we saw it:** `SLUS_011.59` (USA), `SLPM_862.19` (JPN).

### Code vs. data
- **What it is:** an executable mixes **code** (instructions) and **data** (text, tables, numbers). The bytes themselves don't say which is which; a disassembler must be told, or must work it out by following the code.
- **High-level analogy:** a `.py` file where some lines are statements and some are giant string or list literals. Running a string as code is nonsense.
- **Where we saw it:** Ghidra showed `# of Instructions: 0` after import until we pressed **D** at the entry point.

### Address / memory address
- **What it is:** a number naming one byte in the console's memory. PS1 RAM is 2 MB, seen by the CPU at `0x80000000`-`0x801FFFFF`.
- **High-level analogy:** an index into one giant `bytearray` that is all of memory.
- **Where we saw it:** everything in Ghidra is shown by address (`80038270`, ...).

### Pointer
- **What it is:** a value that holds the **address** of something else. In assembly it's just a 4-byte number stored as data.
- **High-level analogy:** a Python variable that refers to an object, or an index stored in one list that points into another.
- **Where we saw it:** the table at `0x80056B78` holds 4 pointers to the `\XA\BUST2_0x.XA` filename strings.

### Load address
- **What it is:** where in RAM the executable's code gets copied.
- **High-level analogy:** where the file gets unpacked to.
- **Where we saw it:** `0x80010000`, so file offset `0x800` becomes RAM address `0x80010000`.

### Entry point
- **What it is:** the address of the first instruction that runs. It's guaranteed to be code, which makes it the safe starting point for disassembly.
- **High-level analogy:** `if __name__ == "__main__":`.
- **Where we saw it:** USA `0x80038270`, JPN `0x80035D98`.

### Startup code and `main()`
- **What it is:** a small piece of SDK-provided code at the entry point that prepares the machine (zeroes BSS, sets up the stack and heap), then calls the game's `main()`.
- **High-level analogy:** what Python does before your first line runs.
- **Where we saw it:** `0x80038270` onward. `jal 0x8001E840` just after the BSS loop is **likely** `main()`.

### BSS (zero-initialised globals)
- **What it is:** the memory region holding global variables that start at 0. It isn't stored in the executable (that would waste disc space on zeros), so the startup code clears it in RAM.
- **High-level analogy:** `counter = 0` at module level, done for ~200 KB of globals at once.
- **Where we saw it:** the loop at `LAB_80038280` zeroes `0x8005E2E0`-`0x8008F6C0`.

### Stack
- **What it is:** a memory area for temporary values and for remembering where to return after a function call.
- **High-level analogy:** Python's call stack, the thing a traceback prints.
- **Where we saw it:** SYSTEM.CNF and the header both set a stack address (`801FFF00` / `801FFFF0`).

### SDK / library
- **What it is:** pre-written code from the console maker that the game was built with.
- **High-level analogy:** importing a standard library instead of writing `print` yourself.
- **Where we saw it:** the "Library Programs (c) 1993-1997 Sony" string means the game was built with PsyQ, Sony's official SDK.

---

## 4. The CPU and assembly

### CPU, MIPS, R3000A
- **What it is:** the CPU runs the game's instructions. **MIPS** is its instruction set (the "language" it understands). The PS1 uses a MIPS **R3000A** at about 33.9 MHz.
- **High-level analogy:** MIPS is to the CPU what Python syntax is to the Python interpreter.
- **Where we saw it:** every instruction in Ghidra.
- **Other chips:**

| Chip | Job | Runs MIPS? |
|---|---|---|
| CPU (R3000A) | runs the game program | yes |
| GTE (inside CPU) | 3D math helper | no, receives commands |
| GPU | draws polygons and sprites | no, receives commands |
| SPU | sound chip | no |
| CD-ROM controller | reads the disc, filters XA channels | no |

### Machine code vs. assembly
- **What it is:** machine code is the raw bytes the CPU executes. **Assembly** is the human-readable spelling of those same bytes.
- **High-level analogy:** Python bytecode (`.pyc`) vs. the source text you could read.
- **Where we saw it:** bytes `06 80 02 3c` = `lui v0, 0x8006`.

### Disassembly / disassembler
- **What it is:** turning machine code back into assembly. A **disassembler** does it.
- **High-level analogy:** Python's `dis` module.
- **Where we saw it:** pressing **D** in Ghidra at `80038270`.

### Instruction
- **What it is:** one CPU command. Every MIPS instruction is exactly 4 bytes.
- **High-level analogy:** one very small line of code, like `x = x + 4`.

### Data sizes: byte, halfword, word (and Ghidra's different names)
| Bytes | MIPS name | Ghidra name | Load instruction |
|---|---|---|---|
| 1 | byte | `byte` | `lb` / `lbu` |
| 2 | halfword | `word` | `lh` / `lhu` |
| 4 | word | `dword` | `lw` |
- **Watch out:** "word" means 2 bytes in Ghidra but 4 bytes in MIPS.
- **How to tell a value's size:** memory has no labels. Clues: the byte pattern (`EA 00 F3 00 …` = small 2-byte numbers), the value range (501 entries don't fit in 1 byte). Proof: the instruction that reads it (`lhu` = 2 bytes).

### Register
- **What it is:** one of 32 tiny, very fast storage slots inside the CPU, each holding one 32-bit value. Named `v0`, `v1`, `a0`-`a3`, `t0`-`t9`, `s0`-`s7`, `sp`, `ra`, `zero`, etc.
- **High-level analogy:** a handful of local variables. Like `$r` in PowerShell, but there are only 32 and they're shared by all code.
- **Special ones:** `zero` is always 0. `sp` is the stack pointer. `ra` is the return address.
- **Registers vs RAM:** RAM (2 MB on the PS1) is the big, slow warehouse holding code and data; registers are the tiny, instant workbench inside the CPU. MIPS can only compute on registers, so code always goes load (RAM → register), work, store (register → RAM). Addresses like `80056958` are RAM boxes; `v0`/`a0` are workbench slots.
- **Roles by name:** `v0`/`v1` = working values and a function's return value; `a0`-`a3` = arguments passed to the function you're about to call (e.g. `lhu a0,…` then `jal FUN_8001f5e8` hands the loaded value to that function).

### Instructions we've met
| Instruction | Meaning | Python-ish |
|---|---|---|
| `lui r, X` | Load Upper Immediate: put X in the top 16 bits | `r = X << 16` |
| `addiu r, s, N` | add a constant | `r = s + N` |
| `li r, N` | load a small constant (Ghidra's shorthand) | `r = N` |
| `sw r, N(s)` | **store** a 4-byte word to memory | `mem[s + N] = r` |
| `lw r, N(s)` | **load** a 4-byte word from memory | `r = mem[s + N]` |
| `lbu r, N(s)` | load 1 byte, unsigned | `r = mem8[s + N]` |
| `lhu r, N(s)` | load 2 bytes (halfword), unsigned | `r = mem16[s + N]` |
| `addu r, a, b` | add two registers | `r = a + b` |
| `j L` | jump (no return) | `goto L` |
| `sltu r, a, b` | set if less than (unsigned) | `r = 1 if a < b else 0` |
| `bne a, b, L` | branch if not equal | `if a != b: goto L` |
| `jal F` | jump and link: call a function | `F()` |
| `jr ra` | jump to the return address: return | `return` |
| `nop` | do nothing | `pass` |
| `srl r, s, N` / `sll r, s, N` | shift right / left | `r = s >> N` / `r = s << N` |
| | (`sll r, s, 1` = ×2, `sll r, s, 2` = ×4: the usual way to turn an index into a byte offset) | `r = s * 2` |
| `andi r, s, M` | bitwise AND with a constant | `r = s & M` |
| `lwc2` / `swc2` | load / store a GTE register | (hand data to the 3D maths chip) |
| `jr r` (not `ra`) | jump to an address held in a register | jump-table `switch` |

### Constant (immediate)
- **What it is:** a fixed number written inside the instruction itself, the same every run (MIPS: "immediate", the `i` in `addiu`/`lui`). Opposite: a variable, loaded from RAM, which can change.
- **High-level analogy:** in `x = stage * 2`, `2` is the constant, `stage` the variable.
- **Where we saw it:** `addiu v0,v0,0x6958` is stored as `58 69 42 24`; the first two bytes are the constant `0x6958`, little-endian.

### `lui` + `addiu` pair
- **What it is:** an instruction can only carry a 16-bit constant, so a 32-bit address is built in two steps: top half, then bottom half. The bottom half can be negative.
- **Where we saw it:** `lui v0,0x8006` + `addiu v0,v0,-0x1d20` → `0x80060000 - 0x1D20 = 0x8005E2E0`.

### Table lookup (index × size + base)
- **What it is:** reading item N of a table: address = table start + N × item size, then load.
- **High-level analogy:** `table[n]`.
- **Where we saw it (2026-10-14):** stage loader `0x800341ac`-`0x800341c4`: `lbu` the stage number, `addiu` builds the table address `0x80056958`, `sll ,1` multiplies by 2 (2-byte slots), `addu` adds them, `lhu` reads the BUST2.BIN entry number, `jal FUN_8001f5e8` loads that entry.

### Branch delay slot
- **What it is:** on MIPS, the instruction right *after* a branch or jump always runs before the jump takes effect. Ghidra marks it with a leading `_`, as in `_nop`.
- **High-level analogy:** none, really. It's a hardware quirk you learn to read past.
- **Where we saw it:** `_nop` after `bne at,zero,LAB_80038280`.

### Load delay slot (seen live 2026-10-14)
- **What it is:** on the R3000 a value loaded from memory (`lw`/`lhu`/`lbu`…) reaches the register one instruction late.
- **Where we saw it:** breakpoint at `80034198` (the `jal` right after `lhu a0,…`) showed `a0 = 0x1418` = 5144, the *old* value (random ÷ 3), not the entry number. Step one instruction to see the loaded value.

### Loop (in assembly)
- **What it is:** there's no `for` or `while` in assembly. A loop is a label plus a branch that jumps back to it.
- **Worked example:** `LAB_80038280` (the BSS clear):
```
LAB_80038280:
  sw    zero,0(v0)        # mem[v0] = 0
  addiu v0,v0,4           # v0 += 4
  sltu  at,v0,v1          # at = (v0 < v1)
  bne   at,zero,LAB_80038280   # if at: loop again
  _nop                    # delay slot
```
Python: `for a in range(0x8005E2E0, 0x8008F6C0, 4): mem[a] = 0`

### Bit fields (`srl` + `andi`)
- **What it is:** several small numbers packed into one 32-bit word. Shift right to bring a field down, AND to cut it out.
- **Worked example (polygon renderers):** `srl t5,t4,0x6` + `andi t5,t5,0x3fc` = `((w >> 8) & 0xFF) * 4`, i.e. the vertex index in bits 8-15, already multiplied by 4 to address a table of 4-byte entries.

---

## 5. Ghidra

### Ghidra
- **What it is:** NSA-developed free reverse engineering suite: disassembler, decompiler, and database of your notes about a program. Needs Java (JDK 21) installed.

### Project vs. program
- **What it is:** a **project** (`BAG2CE`, stored at `C:\BAG2_ghidra`, outside OneDrive) holds one or more imported **programs**. Imports are copies; original files are never changed.

### Language (processor spec)
- **What it is:** tells Ghidra which CPU the bytes are for. Ours: `MIPS:LE:32:default:default` = MIPS, little-endian, 32-bit, plain variant, default compiler.
- **Wrong choices we hit:** `BE` (wrong byte order) and `16e` (a compressed 16-bit instruction mode the PS1 doesn't have). Read the Description box: "with mips16e" is fine, "in mips16e mode" is not.

### Loader / Raw Binary import
- **What it is:** a **loader** reads a file's header and sets up memory automatically. We did its job by hand: skip the header (offset `0x800`), place the code at `0x80010000`, length `0x4E800`.
- **Verify it:** the Import Results Summary / Memory Map must show `80010000`-`8005e7ff` and the expected MD5.

### Memory map / memory block
- **What it is:** the list of address ranges Ghidra knows about. Ours is one block, `80010000`-`8005e7ff`.

### Label (`LAB_...`)
- **What it is:** a name on an address. Ghidra makes `LAB_<address>` wherever something jumps to. Rename with **L**.

### Cross-reference (XREF)
- **What it is:** a record of "this place is used from there". `XREF[1]: 8003828c(j)` = one jump `(j)` comes from `8003828c`.
- **High-level analogy:** "Find all references" in VS Code.
- **Why it matters:** this is how we'll go from the text `\XA\BUST2_01.XA` to the code that uses it.

### Ghidra's `=>` and `= value` notes
- **What it is:** hints Ghidra adds after an instruction. `=>DAT_8008a308` = "this instruction works out to address `0x8008A308`". `= EAh` at the end of the line = the value currently stored at the address being read.
- **`??`:** Ghidra hasn't been told what type the data is, so it shows one raw byte per row. Fix with **T** (set type).
- **`DAT_` / `FUN_`:** auto-names for data and functions, like `LAB_` for jump targets.
- **Instruction alignment:** MIPS instructions are 4 bytes, so code addresses always end in 0, 4, 8 or C. `FUN_80033325` can't exist; it's `FUN_80033324` (the scene loader). Rename functions you understand with **L** (e.g. `SceneLoader`).

### Auto-analysis
- **What it is:** Ghidra's automatic pass that finds functions, data and references. We skipped it at first so we could point it at the entry point ourselves.

### Keyboard shortcuts used so far
| Key | Action |
|---|---|
| **G** | Go to address |
| **D** | Disassemble here |
| **L** | Rename a label |
| **T** | Set the data type here (e.g. `word`) |
| **[** | Make an array of the current type |
| right-click > Convert | Show a value in decimal/hex/char |

---

## 6. Command line (Windows)

### PowerShell vs. cmd
- Use **PowerShell** for this project. cmd is the older shell; its syntax (`%f`, `for %f in (...)`) only matters for old `.bat` files.

### Running a program from the current folder
- PowerShell needs `.\` in front: `.\dumpsxiso`. This stops a downloaded file from impersonating a real command.

### PATH / JAVA_HOME
- **PATH** is the list of folders Windows searches when you type a command name. **JAVA_HOME** tells programs where Java lives. A new terminal is needed to see changes.

### Paths with spaces
- Quote them: `cd "C:\Users\NinSe\OneDrive\Desktop\Bust a Groove 2 CE"`.

### Variables and loops in PowerShell
- `$r` is a variable. `foreach ($r in "USA","JPN") { ... }` runs the block once per value. `$_` is "the current item" inside `ForEach-Object`.

### Project scripts
| Script | Job | Speed |
|---|---|---|
| `tools\xa_info.py` | reads XA sector headers, lists channels | seconds |
| `tools\xa_split.py <file> <outdir>` | decodes each channel to WAV | ~1 min per big file |
| `tools\bag2gltf.py extracted\USA\BUST2.BIN <outdir> [entry / all]` | exports models to .glb | seconds |
| `tools\glbpreview.py <file.glb> <out.png>` | quick 3-view picture of a .glb | seconds |
| `tools\bag2anim.py extracted\USA\BUST2.BIN /123/1` | lists and decodes a character's animation clips | seconds |

---

## 7. Method

### Confirmed / Likely / Unknown
How every finding in this project is tagged. "Sounds the same" is Likely; "hash identical" is Confirmed.

### Static vs. dynamic analysis
- **Static:** reading files and code without running them (Ghidra, our Python scripts).
- **Dynamic:** watching the game run (DuckStation's debugger: breakpoints, memory viewer).

### Hypothesis → test → result
Example from session 1: we predicted US BUST2_03 held the English themes. You listened and found Japanese ones. That disproved the prediction and led to the real channel map. A disproved hypothesis is still progress.

### Verify every setup step
Check the result (Memory Map, MD5, recognisable code) rather than trusting the dialog you filled in.

### Read the format from the code, not just the data
Guessing a layout from bytes works for the first few fields, then stalls. The game's own loader *is* the format specification: find the code that walks the data (here via the GTE instructions → renderer → loader) and every size and order falls out.
Example (models): from the bytes alone we mistook the 6 bounding-box points for vertices; the loader's `addiu a1,a2,0x120` showed the vertices start at +0x120.

---

## 8. 3D graphics on the PlayStation

> **Diagram:** [PS1_ARCHITECTURE.html](PS1_ARCHITECTURE.html) (published: https://claude.ai/artifact/DjJeaeQi4G4LcvX2Ph3htL) shows every chip on the bus, one frame of Pander's stage traced disc → RAM → VRAM → screen, XA audio CD → SPU, and main RAM / VRAM drawn to scale. Added 2026-10-14.

### Encrypted vs. compressed vs. just undocumented
- **What it is:** three different reasons a file looks like garbage. **Encrypted** data is scrambled with a key and looks random. **Compressed** data is packed smaller and also looks nearly random. **Undocumented** data is simply a layout nobody has published; it still shows structure (repeating patterns, small numbers, -1s, zeros).
- **How to tell:** measure **entropy** (how random the bytes are, 0-8 bits per byte). Encrypted ≈ 8.0, compressed ≈ 7.5-8, structured data lower.
- **High-level analogy:** a password-protected zip vs. a normal zip vs. a pickle file from someone else's program.
- **Where we saw it:** the "encrypted" models had at most 7.36 and were readable by eye (`2A 00 00 00` = 42 bones, then a table full of `FF FF FF FF`). Undocumented, not encrypted.

### Vertex, polygon (primitive), normal
- **What it is:** a **vertex** is a 3D point (x, y, z). A **polygon** joins 3 (triangle) or 4 (quad) vertices by **index**. A **normal** is a direction (length 1) saying which way a surface faces; used for lighting.
- **High-level analogy:** `verts = [(x,y,z), ...]`, `tris = [(0,1,2), ...]` (lists of indices into `verts`).
- **Where we saw it:** vertices are 8 bytes `(s16 x, y, z, pad)`; polygons store four 8-bit indices in one 32-bit word.

### Fixed-point numbers (4096 = 1.0)
- **What it is:** the PS1 has no fast fractions, so 1.0 is stored as the integer 4096. 2048 = 0.5; for angles 4096 = 360°.
- **High-level analogy:** storing money as cents (integer) instead of dollars (float).
- **Where we saw it:** normals have length 4096; bone scale 4096 = 1.0; a rotation of 2048 = 180° mirrors the left hip to the right.

### Skeleton / node hierarchy
- **What it is:** the body is a tree of parts (bones/nodes). Each stores its position **relative to its parent**, so moving the hip moves the whole leg.
- **High-level analogy:** nested folders; a file's full path = parent paths + its own name. A bone's world position = parent transforms × its own.
- **Where we saw it:** node table `(parent, next sibling, first child, next root)`; the root (hip) sits at Y = 26401, the legs step down from it.

### GTE (Geometry Transformation Engine)
- **What it is:** the PS1's 3D math co-processor inside the CPU. The CPU loads vertices into GTE registers (`lwc2`), runs a command (e.g. `RTPT` = rotate, translate and project 3 points), and reads the 2D screen positions back (`swc2`, `mfc2`).
- **High-level analogy:** calling numpy for the matrix maths instead of writing Python loops.
- **Where we saw it:** searching the code for the GTE command words led to the helper `0x8001F278`, and from there to the mesh renderer. `NCLIP` (is this triangle facing the camera?) appeared once in each of the 32 polygon renderers.

### GPU packet / primitive / ordering table
- **What it is:** the GPU draws from small command blocks ("packets") in RAM: colour, screen positions, texture coordinates. Packets are linked into an **ordering table** sorted by depth, so far polygons draw first.
- **High-level analogy:** building a list of draw calls, then sorting it by distance before rendering.
- **Where we saw it:** BAG2 builds every packet once at load time (UVs, palette, texture page), then each frame only rewrites positions and colours. That's why the UV layout came from the builder `0x8001FF34`, not from the renderers.

### Texture, CLUT (palette), 4-bit image
- **What it is:** a 4-bit texture stores a 0-15 colour **index** per pixel; a **CLUT** (Colour Look-Up Table) row maps those 16 indices to real colours. Swapping the CLUT row recolours the same image.
- **High-level analogy:** a paint-by-numbers sheet plus a choice of colour key.
- **Where we saw it:** Bi-O's texture page has 13 CLUT rows; each polygon picks its row with one byte. That's how one 256×256 page dresses a whole character.

### Palette / CLUT (Colour Look-Up Table)
- **What it is:** paint-by-numbers. A 4-bit texture pixel stores a number 0-15; the CLUT (a 16-colour list stored in VRAM) says which colour each number means. Swap the CLUT, same pixels, new colours (cheap recolours / alt costumes).
- **CLUT ID:** the palette's VRAM location packed into one 16-bit number: `(y × 64) + (x ÷ 16)`. A textured polygon carries it to tell the GPU which palette to use.
- **Where we saw it (2026-10-14):** Pander's TV photos: 4 photos per 256x256 TIM, each with its own grey CLUT (e.g. x 976, y 48-51).

### VRAM (video RAM)
- **What it is:** the GPU's own 1 MB memory, laid out as a 1024x512 grid of 16-bit pixels. Holds the screen image, textures and palettes (CLUTs). The GPU can only texture from VRAM, never from main RAM.
- **Path of a texture:** disc → main RAM (entry loaded) → VRAM (copied to the x/y in the TIM header) → screen (a polygon command names a VRAM texture page + palette).
- **Double buffering:** two 512x240 screen images at the left of VRAM (top and bottom); the game shows one while drawing the other, then swaps. Looks like a duplicate, not a mirror.
- **Why textures look scrambled in a VRAM viewer:** it shows every slot as one 16-bit colour, so a 4-bit texture appears 4x narrower in wrong colours. Decode with tim2png instead.
- **Where we saw it (2026-10-14):** Pander's TV photos request VRAM x 576-895, y 0-255; to find how the TV picks a photo, watch which VRAM spot its polygon points at.

### Jump table
- **What it is:** a list of code addresses; the program picks one by number and jumps there. It's how compiled `switch` statements often look.
- **High-level analogy:** `handlers = {0: f0, 1: f1, ...}; handlers[t]()`.
- **Where we saw it:** `0x80010380` (node type 0-4 → loader branch). The 32 polygon types each have their own renderer, called in sequence by the dispatcher.

### Validating a file format
- **What it is:** a parser is right when it consumes the data **exactly**: every count leads to the next field, and the last record ends on the last byte. Indices must stay in range.
- **High-level analogy:** a unit test that the parser round-trips every real file.
- **Where we saw it:** 219 model blocks ended at their exact last byte, and 193,085 polygons all had in-range indices. Then the visual check (contact sheets) confirmed it.

## 9. Animation

### Keyframes and delta encoding
- **What it is:** an animation stores each joint's rotation at a series of moments (**keys**). Instead of storing every value in full, BAG2 stores the **change** from the previous key (a **delta**). Small changes fit in one byte; a rare big jump uses an escape code plus more bytes (**variable-length code**).
- **High-level analogy:** `values = list(itertools.accumulate(deltas, initial=start))`.
- **Where we saw it:** clip streams start with a 16-bit starting value, then one byte per key: `byte - 0x78` for bones, or `0xF?` + one more byte for a 12-bit jump. That's why the block looked like noise hovering around zero.

### Rotation order (Euler angles)
- **What it is:** three angles (X, Y, Z) describe a rotation, but the result depends on the **order** they're applied in. Rotating X then Y is different from Y then X.
- **High-level analogy:** "turn left, then lean forward" vs "lean forward, then turn left" end in different poses.
- **Where we saw it:** the game's own routine `0x8001EEF8` builds `Rz · Ry · Rx` (X applied first). We read the order from the code instead of guessing, which closed an open question from the model work.

### Reading code through an emulator of our own
- **What it is:** when a small piece of game code just writes constants, it can be faster to **run** it in a tiny simulator than to read it by hand.
- **Where we saw it:** each character's overlay writes a 30-byte "node slot → animation track" list. `tools\bag2ovlmap.py` runs that code (constants, stores, branches) for all 36 overlays.

### Skinning
- **What it is:** each vertex follows one (or more) bones, so when a bone moves its part of the mesh moves with it. Vertices shared between two parts keep the seam closed.
- **Where we saw it:** stretched triangles in the first animated export showed hands that didn't follow the forearms. The fix (attach hand nodes to the forearm they share seam vertices with) dropped stretching from ~1,000 triangles to near 0.
### Relocations (link-time holes)
- **What it is:** a compiler can't know where `VSync` or a global will end up, so the object file leaves a hole (the `jal` target, or the 16-bit halves of a `lui`/`addiu` pair) plus a note saying what goes there. The linker fills the holes.
- **Where we saw it:** `tools/psyq_sigmatch.py` blanks the holes in each PsyQ `.LIB` module and finds the rest byte for byte in `SLUS_011.59` (VSync at `0x8004010C`, DrawOTagEnv at `0x800486AC`, ...). Reading what the linker wrote into a `jal` hole tells you where the called function lives. That caught one false match (SpuRead looked like SpuWrite). docs/PSYQ_SIGNATURES.md.

## Exercises
Moved to **ASSIGNMENTS.md**, the single list of your assignments, with status, skill stages and a review log.

## Skills to reinforce
- Reading little-endian values from hex.
- Building addresses from `lui` + `addiu` pairs.
- Following XREFs in Ghidra.
- Telling code from data.
- Pulling bit fields out of a word (`srl` + `andi`).
