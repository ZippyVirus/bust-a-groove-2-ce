from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text())
# Expanded native dropdown, twelve choices including exact retail sprites.
assert read(0x8009e58c,1)==6
shot('final_dropdown')
for row,choice in enumerate((4,10,2,3)):
 if row:tap('Down',.15);tap('Cross',.65)
 for _ in range(choice):tap('Down',.10)
 shot('choice_'+str(row));tap('Cross',.15)
assert raw(0x8005490B,2)==bytes.fromhex('a432'),raw(0x8005490B,2).hex()
shot('mapped_rows')
# Cancel must retain the current mapping.
tap('Cross',.7);tap('Down',.1);tap('Triangle',.2)
assert raw(0x8005490B,2)==bytes.fromhex('a432')
tap('Triangle',.8);assert read(0x8009e58c,1)==1;shot('tweaks_return')
# Existing Soundtrack remains usable, then return to native Options.
tap('Up',.1);tap('Up',.1);tap('Cross',.7)
assert read(0x8009e58c,1)==2
tap('Cross',.7);shot('soundtrack_regression');tap('Triangle',.2);tap('Triangle',.7);tap('Triangle',.7)
assert read(0x8009e58c,1)==0
shot('native_options_return')
(HERE/'validation.json').write_text(json.dumps(log,indent=2))
print('Mappings, cancellation, Tweaks return and Soundtrack regression passed',flush=True)
