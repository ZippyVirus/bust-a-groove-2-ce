"""Candidate checks for the supplied Burger Dog slot and shared Hamm alias."""
import ce_paths
import unittest,struct
from pathlib import Path
from bag2font import children
from frida_assets.select_art import convert_art
import burger_select as b

class BurgerSelect(unittest.TestCase):
    def test_candidate_assets_and_hooks(self):
        game=children((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(struct.unpack_from('<I',exe,0x8002D9D4-0x80010000)[0],0x08000000|(b.NATIVE_SETUP>>2)&0x3FFFFFF)
        self.assertEqual(struct.unpack_from('<I',game[40],0x800A211C-0x80098000)[0],0x08000000|(b.NATIVE_IDENTITY>>2)&0x3FFFFFF)
        raw=(b.ROOT/'tools/assets/burger_dog/select_name_native.tim').read_bytes()
        self.assertEqual(struct.unpack_from('<4H',raw,12),(960,256,45,48))
        self.assertLessEqual(b.NATIVE_LABEL+len(raw),b.ART)
        self.assertEqual(game[43][b.NATIVE_LABEL-0x800A8000:b.NATIVE_LABEL-0x800A8000+len(raw)],raw)
        self.assertEqual(struct.unpack_from('<4BH',game[40],0x800A2F00-0x80098000+22*8),(0,0,177,48,1))
        # The setup uploads the new TIM and retains the safe page-31 selection.
        import capstone
        md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
        setup=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(game[43][0xA00:0xA6C],b.NATIVE_SETUP)]
        self.assertIn('addiu $t1, $zero, 0x1f',setup)
        self.assertIn('lui $a0, 0x800c',setup)
        self.assertIn('addiu $a0, $a0, -0x6234',setup)
        # Burger Dog's setup continues into the SOUNDTRACK preloader (2026-11-18,
        # decomp/character_select/readable/select_soundtrack/soundtrack_preload.c at 800A8330), which
        # calls Gas-O's (decomp/gaso/select/gaso_select.c at 800A8260), then Pinky's
        # (decomp/pinky/select/pinky_select.c at 800A8A68), which ends in Hamm's setup at 800A8100:
        # the chain still reaches Hamm.
        self.assertIn('j 0x800a8330',setup)
        preload=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(game[43][0x330:0x800],0x800A8330)]
        self.assertIn('jal 0x800a8260',preload)
        gaso=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(game[43][0x260:0x2F8],0x800A8260)]
        self.assertIn('j 0x800a8a68',gaso)
        pinky=[f'{i.mnemonic} {i.op_str}' for i in md.disasm(game[43][0xA68:0xB00],0x800A8A68)]
        self.assertIn('j 0x800a8100',pinky)
        template=children(game[40])[1]
        self.assertEqual(game[43][b.ART-0x800A8000:b.ART-0x800A8000+0x90A0],
                         convert_art(b.ROOT/'tools/assets/burger_dog/select_art.png',template)[0])
        self.assertEqual(tuple(game[40][0x800A2E80-0x80098000+22*4:0x800A2E80-0x80098000+23*4]),(74,166,184,0))
        self.assertEqual(struct.unpack_from('<2b5h',game[40],0x800A3000-0x80098000+22*12),
                         (0,-1,-1,-1,-1,-1,-1))

if __name__=='__main__':unittest.main()
