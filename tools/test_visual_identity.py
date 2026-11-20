"""Execute the candidate's small campaign helper, including R3000 delay slots."""
import ce_paths
import struct,unittest
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
START=0x8002DB10

def run(code,character,costume,side):
    regs=[0]*32;regs[2]=0x8005FB90+side*4;regs[4]=side;regs[3]=12;regs[31]=0x123400
    memory={0x8005FB90+side*4+i:b for i,b in enumerate(struct.pack('<I',character))}
    memory[0x8005FB58+side]=costume
    pc=START;branch=None;load=None
    for step in range(24):
        if pc==regs[31]:return regs
        w=struct.unpack_from('<I',code,pc-START)[0];op=w>>26;rs=w>>21&31;rt=w>>16&31;rd=w>>11&31
        imm=struct.unpack('<h',struct.pack('<H',w&65535))[0]
        next_branch=None;next_load=None;write=None
        if w==0:pass
        elif op==35:
            at=(regs[rs]+imm)&0xffffffff
            next_load=(rt,sum(memory.get(at+i,0)<<(i*8) for i in range(4)))
        elif op==36:next_load=(rt,memory.get((regs[rs]+imm)&0xffffffff,0))
        elif op==15:write=(rt,(w&65535)<<16)
        elif op==9:write=(rt,(regs[rs]+imm)&0xffffffff)
        elif op==11:write=(rt,int(regs[rs]<(imm&0xffffffff)))
        elif op==5:next_branch=pc+4+imm*4 if regs[rs]!=regs[rt] else pc+8
        elif op==0 and w&63==33:write=(rd,(regs[rs]+regs[rt])&0xffffffff)
        elif op==0 and w&63==8:next_branch=regs[rs]
        else:raise AssertionError(f'Unexpected helper instruction {w:08X}')
        if load:regs[load[0]]=load[1]
        if write:regs[write[0]]=write[1]
        regs[0]=0;pc=branch if branch is not None else pc+4
        branch=next_branch;load=next_load
    raise AssertionError('Helper did not return')

class VisualIdentityTests(unittest.TestCase):
    def test_campaign_heat_mirror_checks_real_identity(self):
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        code=exe[START-0x80010000:START-0x80010000+44]
        for side in (0,1):
            for character in range(18):
                for costume in range(8):
                    result=run(code,character,costume,side)
                    expected=0xffffffff if character==0 and costume>=2 else character
                    self.assertEqual(result[5],expected,(side,character,costume))
                    self.assertEqual(result[3],12) # original branch delay constant preserved
    def test_campaign_call_site_uses_visual_identity_helper(self):
        from bag2font import children
        game=children((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        flow=game[4][12:]
        word=struct.unpack_from('<I',flow,0x800963E4-0x8008F6C0)[0]
        if word==0x0C000000|((START>>2)&0x03ffffff):return
        # Since 2026-11-19 (combat rebalance) the 1P load (Match_Prepare 800962F4) is compiled C
        # (decomp/game_flow/match_judge/match_load.c pick_opponent), with the helper's rule made in C: run it.
        self.check_compiled_campaign_mirror(flow)
    def check_compiled_campaign_mirror(self,flow):
        import json
        from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN
        import unicorn.mips_const as R
        sym=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
        entry=struct.unpack_from('<I',flow,0x800962F4-0x8008F6C0)[0]
        self.assertEqual(entry,0x08000000|((sym['OnePlayer_Load']>>2)&0x03ffffff),
            'the 1P load slot is neither the native call site nor the compiled entry in this checkout receipt')
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        uc=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);uc.mem_map(0,0x200000)
        uc.mem_write(0x10000,exe[:0x80000]);uc.mem_write(0x8008F6C0&0x1FFFFFFF,flow)
        w=lambda a,d:uc.mem_write(a&0x1FFFFFFF,bytes(d))
        DONE=0x80000300
        for side in (0,1):
            other=side^1
            for character in range(18):
                for costume in range(8):
                    identity=-1 if character==0 and costume>=2 else character
                    if identity==12:identity=5      # retail: id 12 mirrors as 5
                    for c in range(18):
                        w(0x8005FBB8,[side]);w(0x8005FB50,[0]);w(0x8005FC7C,[0]);w(0x8005FB78,[0]*17)
                        w(0x800526AC,[c]);w(0x8005FB90+side*4,struct.pack('<i',character));w(0x8005FB58+side,[costume])
                        w(0x8005FB90+other*4,struct.pack('<i',0x55));w(0x8005FB58+other,[0x55])
                        uc.reg_write(R.UC_MIPS_REG_SP,0x801FE000);uc.reg_write(R.UC_MIPS_REG_RA,DONE)
                        uc.emu_start(sym['pick_opponent'],DONE,count=2000)
                        got=(struct.unpack('<i',uc.mem_read((0x8005FB90+other*4)&0x1FFFFFFF,4))[0],
                             uc.mem_read((0x8005FB58+other)&0x1FFFFFFF,1)[0])
                        want=(c,(costume+1)&1 if identity==c else 0)
                        self.assertEqual(got,want,(side,character,costume,c))
if __name__=='__main__':unittest.main()
