# CE patch organization

Edit mapped game instructions and data in `BAG2_ghidra/BAG2CE_Studio.gpr`.
See `docs/GHIDRA_WORKFLOW.md`. Exported changes live in `ghidra/edits.json`
and apply last, after strict baseline and expected-byte checks.

`manifest.json` is the feature catalog for the older guarded patch sources.
The existing generators still produce these sources for assets, allocations,
and the CE base. Their filenames and application order remain compatible.
Register new sources in the catalog; unregistered sources stop the build.

The builder combines selected sources into one guarded patch per target file
in `BAG2_build/candidate/patches/`. For the Frida profile this is two patches:
the executable and BUST2 archive. Feature headings identify each section.
`index.json` records every source, feature, checksum, change count and recorded
test status. Each target retains the original operation order, including
changes whose expected bytes depend on an earlier patch. Bytes are never
flattened into an unguarded overwrite.

Source files are retained for generator compatibility and audit history.
The generated consolidated files are build output, not another editing source.
Title artwork and replacement assets remain packing steps, and are listed
separately in the disc manifest. Ghidra analysis names/comments do not alter
game bytes by themselves.

## Guarded source format

```text
# name: Short feature name
# region: USA
# file: SLUS_011.59
# description: What changes and why.
# tested: Actual validation or untested
80035774: 20 00 22 2a -> e0 00 22 2a
@0x1234: aa bb -> cc dd
```

Addresses without `@` are executable RAM addresses; `@` uses a raw file offset.
Bytes appear in file order. Expected bytes must match before replacement.
Use the wrapper in `docs/BUILD_WORKFLOW.md` for candidate builds and publication.
