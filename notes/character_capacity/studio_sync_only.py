"""Later passes of the capacity import: C sync, campaign icons and export (run under the Ghidra lock). The export includes whatever
else canonical Studio holds; notes/character_capacity/reconcile_edits.py then separates this task's bytes."""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import studio_import as S
S.run('tools/ce_c.py', 'sync')
print(S.script('BAG2CE_ExportEdits.java')[-300:])
S.run('tools/campaign_icons.py', '--apply')
print(S.script('BAG2CE_ExportEdits.java')[-300:])
