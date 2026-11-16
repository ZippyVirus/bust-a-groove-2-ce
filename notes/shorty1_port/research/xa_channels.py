import sys,collections,math
SEC=2336
for path in sys.argv[1:]:
    d=open(path,'rb').read(); n=len(d)//SEC
    cnt=collections.Counter(); first={}; last={}; fileno=collections.Counter(); coding={}
    for i in range(n):
        s=d[i*SEC:(i+1)*SEC]
        if s[2]&4:
            ch=s[1]; cnt[ch]+=1; first.setdefault(ch,i); last[ch]=i; fileno[(ch,s[0])]+=1; coding[ch]=s[3]
    print(path, 'sectors',n)
    for ch in sorted(cnt): print('  ch',ch,'audio',cnt[ch],'first',first[ch],'last',last[ch],'coding %02X'%coding[ch],'secs %.2f'%(cnt[ch]/18.75), 'ceil',math.ceil(cnt[ch]/18.75))
