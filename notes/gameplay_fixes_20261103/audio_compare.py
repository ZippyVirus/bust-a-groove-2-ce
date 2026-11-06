"""Audio research only. Decode the source; prepare level-matched audition PCM.
No disc/assets are edited. Originals remain read-only.
"""
import hashlib,json,math,struct,sys,time,wave
from pathlib import Path
import numpy as np
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
from xa_split import decode_sector
OUT=ROOT/'BAG2_build/generated/audio_compare';OUT.mkdir(parents=True,exist_ok=True)
SOURCE=ROOT/'extracted/BAG1_JPN/XA/DANCEXA1.XA'
def decode():
 cache=OUT/'hamm_source.npy'
 if cache.exists():return np.load(cache)
 raw=SOURCE.read_bytes();state=[[0,0],[0,0]];blocks=[];count=0
 for at in range(0,len(raw),2336):
  sec=raw[at:at+2336]
  if sec[1]!=3 or not sec[2]&4:continue
  assert sec[3]==1,(count,sec[:8].hex())
  l,r=decode_sector(sec[8:2312],True,state);blocks.append(np.stack((l,r),axis=1).astype(np.int16));count+=1
 pcm=np.concatenate(blocks);np.save(cache,pcm);print('decoded',len(pcm),count,flush=True);return pcm

def metrics(pcm):
 a=pcm.astype(float)/32768
 window=a[378000:]
 return dict(samples=len(pcm),rms_dbfs=float(20*np.log10(np.sqrt(np.mean(window**2)))),
  peak_dbfs=float(20*np.log10(np.abs(a).max())),clipped_fraction=float(np.mean(np.abs(a)>=32767/32768)))
def wav(path,a):
 with wave.open(str(path),'wb') as w:
  w.setnchannels(2);w.setsampwidth(2);w.setframerate(37800);w.writeframes(a.astype('<i2').tobytes())
if __name__=='__main__':
 pcm=decode();print(metrics(pcm),flush=True)
 # Audition only: +8dB plus linked-channel look-ahead limiting. Peak envelope
 # anticipates 5ms; release 50ms. This is a research candidate, not a chosen mix.
 a=pcm.astype(float)/32768;peak=np.max(np.abs(a),axis=1)*10**(8/20)
 ahead=189;release=math.exp(-1/(37800*.05))
 # Sliding maximum over the next 5ms via a monotonic deque, O(samples).
 from collections import deque
 q=deque();env=np.empty(len(peak));gain=1.
 for i in range(len(peak)-1,-1,-1):
  while q and q[0]>=i+ahead:q.popleft()
  while q and peak[q[-1]]<=peak[i]:q.pop()
  q.append(i);env[i]=peak[q[0]]
 for i in range(len(peak)):
  wanted=min(1.,.72/max(env[i],1e-12))
  gain=wanted if wanted<gain else wanted+(gain-wanted)*release
  env[i]=gain
 b=np.clip(np.rint(a*10**(8/20)*env[:,None]*32768),-32768,32767).astype(np.int16)
 print('audition',metrics(b),flush=True)
 wav(OUT/'hamm_limited_audition.wav',b)
 # Both audition clips include the current mix gain: current port255 vs
 # alternative170, then identical output headroom for convenient playback.
 start,end=378000,37800*30
 current=np.clip(pcm[start:end].astype(float)*255/128,-32768,32767)
 alternative=np.clip(b[start:end].astype(float)*170/128,-32768,32767)
 wav(OUT/'hamm_current_20s.wav',current);wav(OUT/'hamm_louder_20s.wav',alternative)
 (OUT/'measurements.json').write_text(json.dumps(dict(source=str(SOURCE),
  source_file_sha256=hashlib.sha256(SOURCE.read_bytes()).hexdigest(),original=metrics(pcm),
  audition=metrics(b),provisional_gain_db=8,threshold=.72,lookahead_ms=5,release_ms=50),indent=2)+'\n')
