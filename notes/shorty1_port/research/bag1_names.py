import struct,sys
p=sys.argv[1]; m=open(p,'rb').read(); load=struct.unpack_from('<I',m,0x18)[0]; body=m[0x800:]
def addr_of(s):
    i=body.find(s.encode()+b'\0'); return load+i if i>=0 else None
def cstr(a):
    o=a-load; e=body.find(b'\0',o); return body[o:e].decode('latin1')
targets={}
for i in range(0,len(body)-3,4):
    w=struct.unpack_from('<I',body,i)[0]
    if load<=w<load+len(body):
        o=w-load
        try: s=cstr(w)
        except: continue
        if ('P_' in s or 'ST_' in s) and s.upper().endswith('.DFS'): targets.setdefault(load+i,s)
# group consecutive runs
run=[];prev=None
for a in sorted(targets):
    if prev is not None and a!=prev+4:
        if len(run)>=10: print('table %08X n=%d'%(run[0][0],len(run)),[ (k,s.split('\\')[-1]) for k,(x,s) in enumerate(run)])
        run=[]
    run.append((a,targets[a])); prev=a
if len(run)>=10: print('table %08X n=%d'%(run[0][0],len(run)),[ (k,s.split('\\')[-1]) for k,(x,s) in enumerate(run)])
