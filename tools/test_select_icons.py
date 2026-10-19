"""Exercise the emitted selection remapper with PS1 branch/load delays."""
import struct
import unittest

import select_icons as icons


def remap(p1, p2):
    a = icons.program()
    code = a.finish()
    regs = [0] * 32
    memory = {}
    def put(addr,value,size):
        for i in range(size):memory[addr+i]=(value>>(i*8))&255
    def get(addr,size):return sum(memory.get(addr+i,0)<<(8*i) for i in range(size))
    for side,(cid,costume) in enumerate((p1,p2)):
        put(0x8005FB90+4*side,cid,4)
        put(0x8005FB58+side,costume,1)
    pc = a.labels['fix']
    pending_load = pending_branch = None
    for _ in range(80):
        if pc == 0x80096E00:
            return [(get(0x8005FB90+4*s,4),get(0x8005FB58+s,1)) for s in (0,1)]
        w=struct.unpack_from('<I',code,pc-icons.CODE)[0]
        op,rs,rt=w>>26,(w>>21)&31,(w>>16)&31
        imm=w&65535
        signed=imm-65536 if imm&32768 else imm
        address=(regs[rs]+signed)&0xffffffff
        write=load=branch=None
        if w==0:pass
        elif op==15:write=(rt,imm<<16)
        elif op==35:load=(rt,get(address,4))
        elif op==11:write=(rt,int(regs[rs]<(signed&0xffffffff)))
        elif op in (40,43):put(address,regs[rt],1 if op==40 else 4)
        elif op==5:branch=pc+4+signed*4 if regs[rs]!=regs[rt] else pc+8
        elif op==2:branch=((pc+4)&0xf0000000)|((w&0x3ffffff)<<2)
        else:raise AssertionError(hex(w))
        if pending_load and pending_load[0]:regs[pending_load[0]]=pending_load[1]
        if write and write[0]:regs[write[0]]=write[1]
        pc = pending_branch if pending_branch is not None else pc+4
        pending_load,pending_branch=load,branch
    raise AssertionError('No return')


class SelectIconsTests(unittest.TestCase):
    def test_existing_characters_preserved_on_both_sides(self):
        for cid in range(19):
            for costume in range(2):
                self.assertEqual(remap((cid,costume),(cid,costume)),[(cid,costume)]*2)

    def test_each_new_test_position_safely_becomes_heat(self):
        for cid in range(19,24):
            self.assertEqual(remap((cid,1),(18,0)),[(0,0),(18,0)])
            self.assertEqual(remap((18,0),(cid,1)),[(18,0),(0,0)])

    def test_screen_order_and_top_left_grid(self):
        screen=[n for row in icons.ROWS for n in row if n]
        self.assertEqual(sorted(screen),list(range(1,25)))
        self.assertEqual([icons.SPRITES[n-1] for n in screen[18:24]],list(range(23,29)))
        self.assertEqual(icons.ROWS[0],[1,3,6,2])
        self.assertEqual(icons.ROWS[6],[0,0,0,0])
        self.assertEqual(len(icons.SPRITES),24)

    def test_atlas_upload_is_outside_existing_select_textures(self):
        from bag2icons import audit, overlaps
        rect=dict(x=960,y=0,w=44,h=196)
        self.assertFalse(any(overlaps(rect,r) for r in audit(icons.ROOT/'extracted/USA/BUST2.BIN')['entry13_tim_rectangles']))
        tim=icons.atlas()
        self.assertEqual(len(tim),20+176*196//2)
        self.assertEqual(struct.unpack_from('<4H',tim,12),(960,0,44,196))


if __name__=='__main__':unittest.main()
