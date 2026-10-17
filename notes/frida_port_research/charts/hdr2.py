from common import *
for i in range(231,246):
    b=[d for p,k,n,d in rows_of(bag2_entry(i)) if p=='/0'][0]
    body=b[12:]
    w=struct.unpack_from('<36I',body,0)
    print(i, ' '.join('%x'%x for x in w))
