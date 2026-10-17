from common import *
import glob
for f in sorted(glob.glob(os.path.join(B1,'STAGEE','*.DFS'))):
    b=open(f,'rb').read()
    print(os.path.basename(f), [(p,k,n) for p,k,n,_ in rows_of(b) if p.count('/')==1])
for i in range(231,246):
    b=bag2_entry(i)
    print(i, [(p,k,n) for p,k,n,_ in rows_of(b) if p.count('/')==1])
for f in ['PLAYER1E/P_FRIEA1.DFS','PLAYER2/P_FRIEA2.DFS']:
    b=open(os.path.join(B1,f),'rb').read()
    print(f, [(p,k,n) for p,k,n,_ in rows_of(b)])
