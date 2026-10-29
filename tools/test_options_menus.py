"""Packing boundaries and texture preservation for the new submenu allocation."""
import struct
import unittest
from unittest.mock import patch
import build_options_menus as M
import ce_ghidra as G

def archive(entries,kind=b'DF2_'):
    result=bytearray(kind+struct.pack('<I',len(entries))+bytes(8*len(entries)))
    for i,e in enumerate(entries):
        struct.pack_into('<II',result,8+i*8,len(result),len(e));result+=e
    return bytes(result)

class Regions(unittest.TestCase):
    def test_separate_prefix_and_extension(self):
        raw=archive([b'DBI_'+struct.pack('<II',32,100)+bytes(range(32))])
        self.assertEqual(G.span(raw,dict(kind='overlay',entry=0,mapped_size=8)),(28,8))
        self.assertEqual(G.span(raw,dict(kind='overlay_region',entry=0,offset=8,size=24)),(36,24))
        for offset,size in [(-1,4),(30,4),(32,1),(0,0)]:
            with self.assertRaisesRegex(ValueError,'outside initialized'):
                G.span(raw,dict(kind='overlay_region',entry=0,offset=offset,size=size))
        with self.assertRaisesRegex(ValueError,'outside initialized'):
            G.span(raw,dict(kind='overlay',entry=0,mapped_size=33))

    def test_growth_preserves_prefix_extent_and_other_entries(self):
        empty=archive([b'none'],b'DFS_')
        entries=[empty]*15
        prefix=bytes([123])*M.PREFIX
        entries[2]=b'DBI_'+struct.pack('<II',M.PREFIX,0xF3E41)+prefix
        raw=archive(entries)
        with patch.object(M,'extension',return_value=bytes(M.SIZE)):
            grown=M.build(raw)
        old=M.child(raw,2); new=M.child(grown,2)
        self.assertEqual(old[12:],new[12:12+M.PREFIX])
        self.assertEqual(sum(struct.unpack_from('<II',old,4)),sum(struct.unpack_from('<II',new,4)))
        for i in range(15):
            if i!=2:
                self.assertEqual(M.table(raw)[i],M.table(grown)[i])
                self.assertEqual(M.child(raw,i),M.child(grown,i))

    def test_supplied_palettes_and_texels_are_exact(self):
        payload=M.extension()
        for page,name in M.NAMES.items():
            ptr,w,h=struct.unpack_from('<I2H',payload,0x3F00+page*8)
            source=(M.ROOT/f'tools/assets/options/{name}.tim').read_bytes()
            actual=payload[ptr-M.START:ptr-M.START+len(source)]
            self.assertEqual(source[20:52],actual[20:52])
            self.assertEqual(source[64:],actual[64:])
            self.assertEqual((w,h),(struct.unpack_from('<H',source,60)[0]*4,struct.unpack_from('<H',source,62)[0]))

if __name__=='__main__': unittest.main()
