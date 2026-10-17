import bag,re,subprocess,sys
mods={'exe':bag.exe, **{'o%d'%k:v for k,v in bag.OVL.items()}}
xr={}
for n,m in mods.items():
    xr[n]=bag.xrefs(m,(0x80010000,0x80200000))
for line in open('mulscan.txt'):
    n,rng,k=line.split(); a,b=[int(x,16) for x in rng.split('..')]
    if k=='x28': continue
    near=sorted({v for (ad,v,op) in xr[n] if a-80<=ad<=b+60 and (v>=0x8004F000 or n!='exe')})
    print(n,rng,k,' '.join('%08X'%v for v in near if not (0x80050000<=v<0x80050200 or 0x80090000<=v<0x80090200 or 0x80060000<=v<0x80060100 or 0x80080000<=v<0x80080100)))
