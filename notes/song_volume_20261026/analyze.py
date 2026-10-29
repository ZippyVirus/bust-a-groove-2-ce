"""Compare decoded XA PCM using equal 10..70 second music windows.

RMS is signal energy, not a perceptual LUFS measurement. Original XA inputs
are read only. Decode uses the project's existing XA ADPCM decoder.
"""
import sys,json,math,hashlib,time
from pathlib import Path
import numpy as np
sys.path.insert(0,'tools')
from xa_split import decode_sector
ROOT=Path.cwd();HERE=Path(__file__).resolve().parent
exe=(ROOT/'BAG2_build/candidate/prelink/SLUS_011.59').read_bytes()[0x800:]
vol=exe[0x80048e70-0x80010000:0x80048e70-0x80010000+32]

def analyze(path,ch,name,track,limit=70):
    data=path.read_bytes();state=[[0,0],[0,0]];parts=[];rate=None;digest=hashlib.sha256()
    for i in range(0,len(data),2336):
        sec=data[i:i+2336]
        if sec[1]!=ch or not sec[2]&4:continue
        assert not sec[3]&16,'8-bit XA needs another decoder'
        rate=18900 if sec[3]&4 else 37800
        assert sec[3]&1,'Expected stereo'
        digest.update(sec[8:2312])
        if len(parts)*2016<rate*limit:
            left,right=decode_sector(sec[8:2312],True,state)
            parts.append(np.stack((left,right),axis=1).astype(np.int16))
    pcm=np.concatenate(parts).astype(np.float64)/32768
    pcm=pcm[rate*10:rate*limit]
    rms=np.sqrt(np.mean(pcm**2));peak=np.max(np.abs(pcm))
    blocks=pcm[:len(pcm)//rate*rate].reshape(-1,rate,2)
    levels=20*np.log10(np.maximum(np.sqrt(np.mean(blocks**2,axis=(1,2))),1e-12))
    out=dict(name=name,track=track,channel=ch,path=str(path),sample_rate=rate,
        measured_seconds=len(pcm)/rate,rms_dbfs=20*math.log10(rms),peak_dbfs=20*math.log10(peak),
        one_second_rms_percentiles_dbfs=np.percentile(levels,[10,50,90]).tolist(),
        volume_table=vol[track],xa_payload_sha256=digest.hexdigest(),
        clipped_samples=int(np.sum(np.abs(pcm)>=32767/32768)))
    mono=pcm.mean(axis=1)
    out['mono_rms_dbfs']=20*math.log10(float(np.sqrt(np.mean(mono**2))))
    print(name,round(out['rms_dbfs'],2),'dBFS RMS;',round(out['peak_dbfs'],2),'peak',flush=True)
    return out

if __name__=='__main__':
    rows=[];full='--full' in sys.argv
    names=['Heat','Strike','Comet US','Tsutomu','Kelly US','Shorty US','Pander','Kitty-N US','Hiro','Bi-O','Capoeira','Robo-Z']
    for track in list(range(12))+[18,20,21,23,27,29]:
        file=track//8+1;ch=track%8
        path=ROOT/(f'extracted/USA/XA/BUST2_{file:02}.XA' if file<4 else 'BAG2_build/generated/frida_model/BUST2_04.XA')
        name=names[track] if track<12 else {18:'Comet JP',20:'Kelly JP',21:'Shorty JP',23:'Kitty-N JP',27:'Hamm JP',29:'Frida US'}[track]
        rows.append(analyze(path,ch,name,track,180 if full else 70))
        (HERE/('levels_full.json' if full else 'levels.json')).write_text(json.dumps(rows,indent=2)+'\n')
