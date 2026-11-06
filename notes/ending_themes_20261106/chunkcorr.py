import sys; sys.path.insert(0,'tools')
import numpy as np, ending_themes as T
track=int(sys.argv[2]); th=T.decode(T.XaFile(track>>3).audio(track&7)).astype(float).mean(1)[:int(120*37800)]
x=np.frombuffer(open(sys.argv[1],'rb').read(),np.int16).astype(float).reshape(-1,2).mean(1)
R=37800; n=len(th)
TH=np.fft.rfft(th,2*n)
out=[]
for i in range(0,len(x)-R,R//2):
    seg=x[i:i+R]
    if (seg**2).mean()<1: out.append(' sil'); continue
    F=np.fft.irfft(TH*np.conj(np.fft.rfft(seg,2*n)))[:n-R]
    k=int(np.argmax(np.abs(F)))
    c=F[k]/np.sqrt((seg**2).sum()*(th[k:k+R]**2).sum()+1e-9)
    out.append('%.2f@%.1f'%(c,k/R))
print(' '.join(out))
