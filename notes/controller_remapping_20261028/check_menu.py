from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
assert read(0x8009e58c,1)==6
print('state before test',read(0x8009e58c,1))
