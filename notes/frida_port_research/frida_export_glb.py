import sys, struct, importlib.util, os
sys.argv=[sys.argv[0]]+sys.argv[1:]
def L(n,f):
    sp=importlib.util.spec_from_file_location(n,f'tools/{f}'); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m); return m
G=L('g','bag2gltf.py'); C=L('c','bag1conv.py')
def kids(b):
    n=struct.unpack_from('<I',b,4)[0]; return [b[o:o+s] for o,s in struct.iter_unpack('<II',b[8:8+8*n])]
out=sys.argv[1]
for tag,mf,tf,tex_idx in [('FRIEA','PLAYER2/P_FRIEA2.DFS','PLAYER1E/P_FRIEA1.DFS',None),('FRIEB','PLAYER2/P_FRIEB2.DFS','PLAYER1E/P_FRIEB1.DFS',None),
                          ('ST_FRIE','STAGEE/ST_FRIE.DFS','STAGEE/ST_FRIE.DFS',None)]:
    B='extracted/BAG1_USA/'
    mk=kids(open(B+mf,'rb').read()); tk=kids(open(B+tf,'rb').read())
    mi=[i for i,k in enumerate(mk) if k[4:8]==b'\xff'*4][0]
    model=C.convert(mk[mi])
    tims=[G.tim_parse(k) for k in tk if struct.unpack_from('<I',k,0)[0]==0x10 and len(k)>20000]
    use=G.slot_usage(model)
    print(tag,'slots used',use,'tims',[(t['idx'].shape) for t in tims])
    nodes,world,local,tris,missing,parent=G.build(model,25000.0)
    nt,nm=G.write_glb(os.path.join(out,f'bag1_{tag}.glb'),nodes,world,local,tris,tims,'bag1_'+tag)
    print(tag,len(nodes),'joints',nt,'tris',nm,'mats','missing',missing)
