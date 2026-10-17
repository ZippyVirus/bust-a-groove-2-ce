from common import *
def parse(b):
    n=struct.unpack_from('<I',b,4)[0]
    offs=list(struct.unpack_from('<%dI'%n,b,8))+[len(b)]
    return [(offs[i],offs[i+1]-offs[i]) for i in range(n)]
if __name__=='__main__':
    b=open(sys.argv[1],'rb').read()
    for o,s in parse(b):
        print(hex(o),s,b[o:o+4], b[o:o+min(s,72)].hex() if s<200 else '')
