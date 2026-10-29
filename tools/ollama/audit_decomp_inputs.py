"""Compare old first-return and reachable extents for existing Qwen draft addresses."""
import json
import re
from pathlib import Path
from mips_tools import Exe

ROOT = Path(__file__).resolve().parents[2]


def main():
    exe = Exe(ROOT / "extracted/USA/SLUS_011.59")
    addresses = sorted({int(p.name[:8], 16) for p in (ROOT / "notes/qwen_out").glob("*.md")
                        if re.match(r"^[0-9A-Fa-f]{8}(?:_|\.)", p.name)})
    rows = []
    for addr in addresses:
        if not exe.base <= addr < exe.end:
            continue
        old = exe.function_end(addr)
        new = exe.function_extent(addr)
        rows.append({"addr": f"0x{addr:08X}", "old_end": f"0x{old:08X}" if old else None,
                     "reachable_end": f"0x{new:08X}" if new else None,
                     "extended_bytes": new - old if new and old else None})
    result = {"checked": len(rows), "extended": sum((r["extended_bytes"] or 0) > 0 for r in rows),
              "shorter": sum((r["extended_bytes"] or 0) < 0 for r in rows),
              "unknown": sum(r["reachable_end"] is None for r in rows), "rows": rows}
    path = ROOT / "notes/qwen_test/input_extent_audit.json"
    path.write_text(json.dumps(result, indent=2), encoding="utf-8")
    listing = ["# Listings changed by reachable-code traversal", "",
               "Read directly from the US executable. No model-generated claims.", ""]
    for row in rows:
        if row["extended_bytes"]:
            start = int(row["addr"], 16)
            end = max(int(row["old_end"], 16), int(row["reachable_end"], 16))
            listing += [f"## {row['addr']}", "",
                        f"Old exclusive end: {row['old_end']}; reachable exclusive end: {row['reachable_end']}.",
                        "", "```", *exe.listing(start, end), "```", ""]
    path.with_suffix(".md").write_text("\n".join(listing), encoding="utf-8")
    print(json.dumps({k: v for k, v in result.items() if k != "rows"}, indent=2))
    for row in rows:
        if row["extended_bytes"] or row["reachable_end"] is None:
            print(json.dumps(row))


if __name__ == "__main__":
    main()
