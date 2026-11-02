"""Reuse the authored select regression functions with separate combined-build evidence.

Only the final dispatch expression is deferred so OUT can be set before testing.
All original assertions and native controller actions remain intact.
"""
import ast
import json
import os
from pathlib import Path
import sys
import types

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent/'select'
OUT.mkdir(exist_ok=True)
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2351/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT/'BAG2_build/tests/integration-flash')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
import css
css.OUT = OUT

case = sys.argv[1]
script = 'variants.py' if case.startswith('release') else 'regress.py'
path = ROOT/'notes/css_variants_20261101/runtime'/script
tree = ast.parse(path.read_text(),str(path))
last = tree.body.pop()
assert isinstance(last,ast.Expr) and isinstance(last.value,ast.Call) and isinstance(last.value.func,ast.Subscript)
assert ast.unparse(last.value.func.value) == 'globals()'
mod = types.ModuleType('combined_select_'+case)
mod.__file__ = str(path)
sys.modules[mod.__name__] = mod
exec(compile(tree,str(path),'exec'),mod.__dict__)
mod.OUT = OUT
getattr(mod,case)()
report = OUT/(f'{case}_results.json' if script=='variants.py' else f'regress_{case}.json')
result = json.loads(report.read_text())
assert result['checks'] and all(c['ok'] for c in result['checks']),result
print('COMBINED SELECT PASS',case,len(result['checks']),flush=True)
