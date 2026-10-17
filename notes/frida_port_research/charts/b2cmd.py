from mdis import *
d,base=image('b2exe')
def u32(a): return struct.unpack_from('<I',d,a-base)[0]
def u16(a): return struct.unpack_from('<H',d,a-base)[0]
print('masks 8004EDB4:',[hex(u16(0x8004EDB4+2*i)) for i in range(12)])
print('masks 8004EDAC:',[hex(u16(0x8004EDAC+2*i)) for i in range(4)])
for tb in (0x8004EDCC,0x8004F00C):
    ps=[u32(tb+4*i) for i in range(150)]
    print(hex(tb), ' '.join('%x'%p for p in ps))
