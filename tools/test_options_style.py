"""Execute compiled menu drawing with a text spy, including R3000 load delays."""
import json
import unittest
from pathlib import Path
from build_debug_menu import Assembler
from controller_remapping import compile_unit
from hamm_studio import Plan
from test_widescreen import cpu
import widescreen as W

ROOT = Path(__file__).resolve().parents[1]


class OptionsStyle(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.wide, cls.ws = W.compile_menu(dict(PreviousUpdate=0x800A7800,
            PreviousDispatch=0x800A7970, Text=0x8001F970, Effect=0x8002D230, save=0x800A37E0))
        cls.rivals, cls.rv = compile_unit('tools/options_menus/rivals_menu.c', 0x800A0A00,
            dict(NativeFrame=0x80096990,NativeCursor=0x80095E90,NativeText=0x8001F970),
            first='.text.rivals_frame')

    def draw(self, code, base, entry, args, page, row, choice=0, popup=1):
        c = cpu.CPU(); c.blob(base, code)
        for a, v in ((0x8009E58C,page),(0x8009E58D,popup),(0x8009E58F,choice),
                     (0x80191AD5,row),(0x8004F687,16)):
            c.put(a,v,1)
        c.put(0x80191AC4,42); c.put(0x80191AC8,10)
        c.blob(0x800A7970, bytes.fromhex('0800e00300000000'))
        a = Assembler(0x8001F970)
        a.add('''lui t0, 0x801e
 lw t1, 0x1000(t0)
 nop
 sll t2, t1, 3
 addu t2, t2, t1
 sll t2, t2, 2
 addu t2, t2, t0
 sw a0, 0x1010(t2)
 sw a1, 0x1014(t2)
 sw a2, 0x1018(t2)
 sw a3, 0x101c(t2)''')
        for i in range(4,9):
            a.add(f'lw t3, {i*4}(sp)\nnop\nsw t3, {0x1010+i*4}(t2)')
        a.add('addiu t1, t1, 1\nsw t1, 0x1000(t0)\njr ra\nnop')
        c.blob(a.base,a.finish())
        a = Assembler(0x801E0000)
        a.add('addiu sp, sp, -40\nsw ra, 36(sp)')
        for i,v in enumerate(args):
            reg = ('a0','a1','a2','a3')[i] if i<4 else 't0'
            a.add(f'lui {reg}, {v>>16}\nori {reg}, {reg}, {v&65535}')
            if i>=4: a.add(f'sw t0, {i*4}(sp)')
        a.add(f'jal {entry}\nnop\nlw ra, 36(sp)\nnop\njr ra\naddiu sp, sp, 40')
        c.blob(a.base,a.finish()); c.run(a.base)
        return c, [[c.get(0x801E1010+i*36+j*4) for j in range(9)]
                   for i in range(c.get(0x801E1000))]

    def test_widescreen_on_above_off_with_correct_highlight(self):
        for choice in (0,1):
            c, calls = self.draw(self.wide,W.MENU_BASE,self.ws['CE_WidescreenDispatch'],[0],1,3,choice)
            self.assertEqual([(r[3],r[4],r[5]) for r in calls],
                             [(312,149,6 if choice else 5),(312,160,5 if choice else 6)])
            def label(a):
                return bytes(c.mem[a&0x1fffff:(a&0x1fffff)+4]).split(b'\0')[0]
            self.assertEqual([label(r[8]) for r in calls],[b'ON',b'OFF'])
        _, calls=self.draw(self.wide,W.MENU_BASE,self.ws['CE_WidescreenDispatch'],[0],1,3,popup=0)
        self.assertEqual(calls,[], 'Like Vibration, no closed-row value label')

    def test_rivals_moves_choices_only_and_preserves_highlight(self):
        for row in (1,2):
            for off, expected in ((3,14),(15,3),(0,0)):
                args=[128,128,128,312,62+row*28+off,6,0,1,0x801E2000]
                _, calls=self.draw(self.rivals,0x800A0A00,self.rv['CE_RivalsText'],args,5,row)
                self.assertEqual(calls,[args[:4]+[62+(row-1)*28+expected]+args[5:]])
        args=[128,128,128,312,93,6,0,1,0x801E2000]
        _, calls=self.draw(self.rivals,0x800A0A00,self.rv['CE_RivalsText'],args,2,1)
        self.assertEqual(calls,[args], 'Soundtrack US/JP order must remain unchanged')
        args=[128,128,128,312,77,6,0,1,0x801E2000]
        _, calls=self.draw(self.rivals,0x800A0A00,self.rv['CE_RivalsText'],args,2,1)
        self.assertEqual(calls,[args[:4]+[76]+args[5:]], 'Soundtrack lower baseline matches Vibration')

    def test_imported_style_matches_compiled_sources(self):
        p=Plan()
        self.assertEqual(p.get('CE Options Menus',W.MENU_BASE,W.MENU_LIMIT-W.MENU_BASE),
                         self.wide+bytes(W.MENU_LIMIT-W.MENU_BASE-len(self.wide)),
                         'Import reviewed Widescreen C into Studio before building')
        self.assertEqual(p.get('CE Options Menus',0x800A0A00,0x600),
                         self.rivals+bytes(0x600-len(self.rivals)),
                         'Import reviewed Rivals C into Studio before building')
        header=(ROOT/'tools/options_menus/options_style.h').read_text()
        for token in ('OPTIONS_POPUP_W = 42','OPTIONS_POPUP_H = 10',
                      'OPTIONS_POPUP_STEP_W = 8','OPTIONS_POPUP_STEP_H = 2',
                      'OPTIONS_CHOICE_TOP = 3','OPTIONS_CHOICE_BOTTOM = 14'):
            self.assertIn(token,header,'Vibration is the fixed styling reference')


if __name__=='__main__': unittest.main()
