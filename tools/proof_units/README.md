Unit modules for tools/prove_exe.py: each `*.py` here defines `UNITS`, a list of dicts with the same keys as the
built-in units (name, entry, source, ret, state(rng) -> dict(mem, args, rets, clobber), stubs {name: (address,
widths[, model])}). One file per routine family so parallel work never edits prove_exe.py itself.
