"""Verify native fade completes by two actual beats before Pinky's first solo."""
import json,hashlib
from vs_setup import *
OUT=Path(__file__).parent/os.environ.get('SOLO_PROBE_NAME','solo_fade_render_lead');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
prepare(start_clock=3330)
symbols=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
hints=R.linked(symbols['CE_ActionHints'],drv.EXE)
# The native chart's first normal section is96beats; timeline times are RAM facts.
solo=read(0x8005F7E0+96*2,2);boundary=read(0x8005F7E0+94*2,2)
rows=[];last=None
for index in range(220):
 step();clock=read(0x8008A354);h=rt(hints,12)
 row=dict(clock=clock,alpha=h[9],turn=read(0x8005FB4A,1),stock=raw(0x8005FC18,100)[77])
 rows.append(row)
 if row['alpha']!=last or boundary-3<=clock<=boundary+3:
  shot(f'fade_clock_{clock}_alpha_{row["alpha"]}',OUT);last=row['alpha']
 if row['turn']==1 and clock>solo+4:break
assert any(r['alpha']==128 for r in rows),'no available prompt before the fade'
faded=next(r['clock'] for r in rows if r['alpha']==0)
assert faded<=boundary,(faded,boundary)
assert all(r['alpha']==0 for r in rows if r['clock']>=boundary)
report=dict(endpoint=drv.URL,cue=str(drv.CUE),solo_timestamp=solo,
 two_beats_before=boundary,fully_faded_clock=faded,rows=rows,
 disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
