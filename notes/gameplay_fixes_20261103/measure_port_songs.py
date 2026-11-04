import sys,json,math
from pathlib import Path
import xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
import song_loudness as S
xml=ET.parse(ROOT/'BAG2_build/hud_names/BAG2CE_USA.xml')
rows=[]
for track in (17,24,25,26,29):
 file=f'BUST2_{track//8+1:02}.XA';path=Path(next(x.get('source') for x in xml.iter('file') if x.get('name')==file))
 raw=path.read_bytes();sectors=[raw[i+8:i+2312] for i in range(0,len(raw),2336) if raw[i+1]==track%8 and raw[i+2]&4]
 a=S.decode_payload(b''.join(sectors));m=S.metrics(a)
 m.update(track=track,path=str(path),source_payload_sha256=S.sha(b''.join(sectors)))
 rows.append(m);print(m,flush=True)
(Path(__file__).parent/'port_song_levels.json').write_text(json.dumps(rows,indent=2)+'\n')
