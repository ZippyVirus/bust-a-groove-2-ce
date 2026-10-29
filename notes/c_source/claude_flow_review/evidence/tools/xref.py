import struct,sys,csv
import os
S=os.environ.get('BAG2_REVIEW_IMG','review_img')+'/'
comps=[('exe','Main_Executable',0x80010000),('cs','Character_Select',0x8008F6C0),('ext','Select_Extension',0x80098000),('pick','Picker',0x800A8000)]
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
entries=set(int(r['entry'],16) for r in csv.DictReader(open('decomp/character_select/raw/linked/_index.csv')))
entries|={0x80090B34,0x8008FCE4}
for tag,f,base in comps:
    d=open(S+f+'.live.bin','rb').read()
    n=len(d)//4
    W=struct.unpack_from('<%dI'%n,d)
    for i,w in enumerate(W):
        a=base+4*i; op=w>>26
        if op in (2,3):
            t=(a&0xF0000000)|((w&0x3FFFFFF)<<2)
            if lo<=t<hi and not (tag in('cs',) and False):
                print(tag,'%08X'%a,'jal' if op==3 else 'j','%08X'%t,'ENTRY' if t in entries else 'INTERIOR')
        if lo<=w<hi and w%4==0:
            print(tag,'%08X'%a,'word','%08X'%w,'ENTRY' if w in entries else 'INTERIOR')
        if op==15: # lui
            rt=(w>>16)&31; up=(w&0xffff)<<16
            for k in range(1,12):
                if i+k>=n: break
                w2=W[i+k]; op2=w2>>26
                if op2 in (9,13) and ((w2>>21)&31)==rt:
                    imm=w2&0xffff
                    v=(up+(imm-0x10000 if (op2==9 and imm&0x8000) else imm))&0xffffffff if op2==9 else up|imm
                    if lo<=v<hi and v%4==0:
                        print(tag,'%08X'%a,'lui/imm','%08X'%v,'ENTRY' if v in entries else 'INTERIOR')
