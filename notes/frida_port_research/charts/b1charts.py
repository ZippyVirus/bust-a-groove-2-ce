"""BAG1 USA: dump song charts (exe ptr table 0x800513DC, 24 entries: 0-11 normal, 12-23 used when option byte 0x8006157C != 0)."""
from mdis import *
d,base=image('b1exe')
ST=['Heat','Strike','Frida','Hamm','Kelly','Shorty','Pinky','Kitty-N','Hiro','Gas-O','Kapoeira','Robo-Z']
def chart(i):
    p=struct.unpack_from('<I',d,0x800513DC-base+4*i)[0]; o=p-base
    h=struct.unpack_from('<3H',d,o); o+=6; secs=[]
    while True:
        v=struct.unpack_from('<H',d,o)[0]; o+=2
        if v==0xffff: break
        secs.append((v&0xff,v>>8))
    return p,h,secs
if __name__=='__main__':
    for i in range(24):
        p,h,s=chart(i)
        print('%2d %-8s %x start=%d frames=%d beats=%d BPM=%.2f sum=%d  %s'%(i,ST[i%12],p,h[0],h[1],h[2],3600*h[2]/h[1],sum(l for l,t in s),' '.join('%d:%d'%(t,l) for l,t in s)))
