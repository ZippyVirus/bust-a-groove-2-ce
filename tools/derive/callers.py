import struct,sys,glob
tgt=int(sys.argv[1],16)
enc=(3<<26)|((tgt&0x0FFFFFFF)>>2)
for f,base in [('main.bin',0x80010000)]+[(g,None) for g in sorted(glob.glob('ovl/*.bin'))]:
    d=open(f,'rb').read();W=struct.unpack_from('<%dI'%(len(d)//4),d)
    hits=[4*i for i,w in enumerate(W) if w==enc]
    if hits: print(f,[hex((base or 0)+h) for h in hits])
