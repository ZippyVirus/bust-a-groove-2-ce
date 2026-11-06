from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'notes/gameplay_fixes_20261103')]
import studio_import as S
print(S.script('BAG2CE_ApplyAnnotations.java',[str(ROOT/'decomp/frida_stage/annotations.json'),'studio']))
print(S.script('BAG2CE_ExportEdits.java',[str(ROOT)]))
