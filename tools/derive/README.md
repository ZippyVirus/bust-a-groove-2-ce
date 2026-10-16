# How bag2_primtable.json was derived

These scripts recover the 32 primitive record layouts straight from the game code, so the table
can be re-checked or re-generated. They need `llvm-objdump` / `llvm-objcopy` (Linux or WSL).

1. `extracted/USA/SLUS_011.59` minus its 0x800-byte header -> `main.bin` (load address 0x80010000).
2. `./dis.sh main.bin 0x80010000 0x80010000 0x8005e800 > main.s`   (whole-executable disassembly)
3. `./dis.sh main.bin 0x80010000 0x80029088 0x80029c70 > disp.txt` (mesh draw dispatcher)
4. Cut the packet builder `0x8001FF34`-`0x80021D5C` out of main.s into `builder.s`.
5. `python3 gentable.py` -> `primtable.json` (= tools/bag2_primtable.json)

- `strides.py`   reads the dispatcher: list pointer/count offset -> renderer, record size, packet size
- `symtrace.py`  symbolic trace of each renderer (which index field goes to which GPU packet vertex,
                 where the lighting/colour comes from) and of the builder (which record bytes become UVs,
                 flags, CLUT row, baked RGB)
- `gentable.py`  joins both traces into one table per primitive type
- `callers.py`   find `jal` callers of an address in main.bin and the overlays

Validation (USA): all 193,085 primitives in all 219 model blocks have in-range vertex and normal
indices; slots 0-5 only; semi-transparency field 0/1 only.
