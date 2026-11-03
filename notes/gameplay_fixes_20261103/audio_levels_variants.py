"""Nonshipping mix comparisons; identical source timing and stereo linkage."""
import sys,json,math
from pathlib import Path
import numpy as np
from collections import deque
sys.path.insert(0,str(Path(__file__).parent));from audio_compare import *
pcm=decode();a=pcm.astype(float)/32768;rows=[]
for boost,threshold in ((6,.49),(8,.49),(10,.49),(12,.49),(8,.72)):
 peak=np.max(np.abs(a),axis=1)*10**(boost/20);q=deque();env=np.empty(len(peak));gain=1.
 for i in range(len(peak)-1,-1,-1):
  while q and q[0]>=i+189:q.popleft()
  while q and peak[q[-1]]<=peak[i]:q.pop()
  q.append(i);env[i]=peak[q[0]]
 for i in range(len(peak)):
  wanted=min(1.,threshold/max(env[i],1e-12));gain=wanted if wanted<gain else wanted+(gain-wanted)*math.exp(-1/(37800*.05));env[i]=gain
 b=np.rint(a*10**(boost/20)*env[:,None]*32768).astype(np.int16)
 final=np.clip(np.rint(b.astype(float)*255/128),-32768,32767).astype(np.int16)
 row=dict(gain_db=boost,threshold=threshold,source=metrics(b),mixed=metrics(final),
  reduction_time_fraction=float(np.mean(env<.999)),source_correlation=float(np.corrcoef(pcm.flatten(),b.flatten())[0,1]))
 rows.append(row);print(row,flush=True)
 tag=f'{boost}_{threshold}'.replace('.','p')
 wav(OUT/f'hamm_{tag}.wav',b);wav(OUT/f'hamm_{tag}_clip.wav',final[378000:37800*30])
(OUT/'variants.json').write_text(json.dumps(rows,indent=2)+'\n')
