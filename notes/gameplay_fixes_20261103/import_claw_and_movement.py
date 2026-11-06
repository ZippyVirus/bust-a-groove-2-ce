"""Guarded canonical Studio delta: four Kitty hold blocks and resident stage predicate."""
from types import SimpleNamespace
from studio_import import *
from hamm_studio import Plan
import bag1_movement as movement
import kitty_claw_visibility as claw

assert request('project_job').get('state') in (None,'idle','complete','failed','error','cancelled')
p=Plan();changes={};guards=[]
for name in claw.VARIANTS:
    c=next(c for c in p.m['components'] if c['name']==name)
    baseline=Path(c['baseline']).read_bytes();base=int(c['base'],16)
    for address,new in claw.patches(name).items():
        expected=baseline[address-base:address-base+len(new)]
        old=p.get(name,address,len(new));assert old==expected,(name,hex(address),'independent byte delta')
        changes.setdefault(name,[]).append(dict(address=f'{address:08X}',old=old.hex(),new=new.hex(),disassemble=True))
        guards.append(dict(component=name,address=hex(address),old_sha256=hashlib.sha256(old).hexdigest(),new_sha256=hashlib.sha256(new).hexdigest()))
old_image=(ROOT/'BAG2_build/hud_names/prelink/SLUS_011.59').read_bytes()
address=movement.CLAMP_GUARD;new=movement.patches()[address]
expected=old_image[0x800+address-0x80010000:][:len(new)]
assert bytes.fromhex('140daa8c00008b8c') in expected,'expected prior spawn/origin guard'
old=p.get('Main Executable',address,len(new));assert old==expected,'independent resident guard delta'
changes['Main Executable']=[dict(address=f'{address:08X}',old=old.hex(),new=new.hex(),disassemble=True)]
guards.append(dict(component='Main Executable',address=hex(address),old_sha256=hashlib.sha256(old).hexdigest(),new_sha256=hashlib.sha256(new).hexdigest()))
address=movement.CLAMP_HOOK;new=movement.patches()[address]
expected=old_image[0x800+address-0x80010000:][:len(new)]
assert expected[4:]==bytes(4),'expected the existing guard jump with nop delay'
old=p.get('Main Executable',address,len(new));assert old==expected,'independent clamp hook delta'
changes['Main Executable'].append(dict(address=f'{address:08X}',old=old.hex(),new=new.hex(),disassemble=True))
guards.append(dict(component='Main Executable',address=hex(address),old_sha256=hashlib.sha256(old).hexdigest(),new_sha256=hashlib.sha256(new).hexdigest()))
# Every expected byte is checked above before the first transaction.
apply_plan(SimpleNamespace(m=p.m,changes=changes))
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
(Path(__file__).parent/'claw_movement_import.json').write_text(json.dumps(dict(guards=guards,programs=list(changes)),indent=2)+'\n')
