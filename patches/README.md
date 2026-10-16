# patches/

Every change Bust a Groove 2 CE makes to the game lives here as a small text file ending in `.patch`. `tools\build.py` applies them to copies of the extracted files and builds a disc. The originals in `extracted\` are never touched.

## Why patches instead of hex-editing
- **Reproducible:** anyone can rebuild the exact same disc.
- **Self-checking:** each line states the *original* bytes. If they don't match (wrong version, wrong address, or another patch got there first), the build stops instead of corrupting the game.
- **Documented:** the header says what, why, which version, and how it was tested.
- **Reversible:** delete or rename the file to undo a change.

## Format
```
# name: Short name
# region: USA
# file: SLUS_011.59
# description: What this changes and why.
# tested: How it was tested (DuckStation / real hardware / untested)
80035774: 20 00 22 2a -> e0 00 22 2a    ; comment: what this instruction becomes
@0x1234: aa bb -> cc dd                 ; '@' means a raw file offset (for non-executable files)
```
- Addresses without `@` are **RAM addresses** as shown in Ghidra. The tool converts them to file offsets.
- Bytes are written in file order (little-endian, as Ghidra shows them in blue).
- Only files ending in `.patch` are used. Rename to `.patch.off` to disable one.

## Building
```
python tools\build.py --check        # verify all patches without building
python tools\build.py                # build BAG2_build\BAG2CE_USA.bin/.cue + MANIFEST.txt
python tools\build.py --no-patches   # rebuild the untouched game (pipeline sanity check)
```
The build folder defaults to the project's `BAG2_build` folder (the project is not in OneDrive; disc images are about 600 MB).
