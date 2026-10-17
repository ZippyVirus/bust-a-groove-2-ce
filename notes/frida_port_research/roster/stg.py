import bag,struct,sys
def dfs_children(e):
    assert e[:4]==b'DFS_',e[:4]
    n=struct.unpack_from('<I',e,4)[0]
    return [e[o:o+s] for o,s in (struct.unpack_from('<II',e,8+8*i) for i in range(n))]
def stage_dbi(entry):
    ch=dfs_children(bag.entry(entry)); d=ch[0]; assert d[:4]==b'DBI_'
    size,bss=struct.unpack_from('<II',d,4); return d[12:12+size],bss,ch
if __name__=='__main__':
    st=[bag.exe.u16(0x80056958+2*i) for i in range(13)]
    print('stage->entry',st)
    tabs=[0x80052E1C,0x80052E50,0x80052E80,0x80052EB0,0x80052EE0,0x80052F10,0x80052F44,0x80052F78,0x80055F98]
    for s,e in enumerate(st):
        body,bss,ch=stage_dbi(e)
        print('stage %2d entry %d dbi body 0x%X bss 0x%X end 0x%08X children %d sizes %s'%(s,e,len(body),bss,0x801DB1B8+len(body)+bss,len(ch),[len(c) for c in ch][:4]))
        print('   ', ' '.join('%08X'%bag.exe.u32(t+4*s) if (t+4*s)<t+ (52 if t in (0x80052E1C,0x80052F10,0x80052F44,0x80052F78,0x80055F98) else 48) else '--------' for t in tabs))
