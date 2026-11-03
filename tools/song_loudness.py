"""Reviewed Hamm music-level asset. Normal builds need no external encoder.
Authoring uses the original Japanese song, linked-channel peak limiting, and
pinned psxavenc 0.3.1. Timing, headers and every other XA channel stay native.
"""
import hashlib,json,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
ASSET=ROOT/'tools/audio_assets/hamm_level.adpcm'
RECIPE=ASSET.with_suffix('.json')
SECTOR=2336;PAYLOAD=2304

def sha(data):return hashlib.sha256(data).hexdigest()
def original_sectors():
 raw=(ROOT/'extracted/BAG1_JPN/XA/DANCEXA1.XA').read_bytes()
 return [raw[i:i+SECTOR] for i in range(0,len(raw),SECTOR) if raw[i+1]==3 and raw[i+2]&4]
def verify():
 spec=json.loads(RECIPE.read_text());data=ASSET.read_bytes();source=original_sectors()
 if len(source)!=2185 or len(data)!=2185*PAYLOAD:raise ValueError('Hamm audio duration changed')
 if sha(data)!=spec['authored_payload_sha256']:raise ValueError('Hamm level asset changed without review')
 if sha(b''.join(s[8:2312] for s in source))!=spec['original_payload_sha256']:
  raise ValueError('Hamm source is not the reviewed Japanese song')
 if any(s[3]!=1 for s in source):raise ValueError('Hamm source coding is not 4-bit stereo37800')
 return data,spec

def apply(source):
 """Replace sound groups only. Preserve native subheaders, padding, EOF and duration.
 Caller recalculates EDC after its existing channel-byte edit.
 """
 data,spec=verify()
 if b''.join(s[8:2312] for s in source)!=b''.join(s[8:2312] for s in original_sectors()):
  raise ValueError('Hamm level input differs from its native source')
 return [s[:8]+data[i*PAYLOAD:(i+1)*PAYLOAD]+s[2312:] for i,s in enumerate(source)]

def decode_payload(data):
 import numpy as np
 from xa_split import decode_sector
 state=[[0,0],[0,0]];blocks=[]
 for i in range(0,len(data),PAYLOAD):
  left,right=decode_sector(data[i:i+PAYLOAD],True,state)
  blocks.append(np.stack((left,right),axis=1).astype(np.int16))
 return np.concatenate(blocks)

def metrics(pcm):
 import numpy as np
 a=pcm.astype(float)/32768;window=a[378000:]
 mixed=np.clip(a*255/128,-1,32767/32768)
 return dict(samples=len(a),rms_dbfs=float(20*np.log10(np.sqrt(np.mean(window**2)))),
  peak=float(np.abs(a).max()),postmix_clipped_fraction=float(np.mean(np.abs(mixed)>=32767/32768)))
