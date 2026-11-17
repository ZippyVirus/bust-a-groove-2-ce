"""Ported stages must turn the lamp match into the bonus, as native stages do (2026-11-09). Reads the built candidate.

Native stage callbacks copy g_HypeVoiceTick into g_BonusStageRequest; without it the lamp matches and nothing pays.
Also guards the JP cigarette smoke calls in Hiro's overlays. See tools/stage_bonus_bridge.py and tools/hiro_jp.py.
"""
import importlib.util
import struct
import unittest

import ce_paths
import hiro_jp
import relayout as R
import stage_bonus_bridge as bonus
from build_frida_model import kids

spec = importlib.util.spec_from_file_location('camera_cpu', ce_paths.ROOT/'notes/frida_port_research/test_camera_director.py')
cpu = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cpu)

BASE = 0x801DB1B8
STAGES = {'Frida': 41, 'Hamm': 49, 'Pinky': 150, 'Gas-O': 210, 'Heat (BAG1)': 230, 'Strike (BAG1)': 152, 'Kelly (BAG1)': 591,
          'Shorty (BAG1)': 599, 'Hiro (BAG1)': 607, 'Kitty-N (BAG1)': 615,
          'Capoeira (BAG1)': 623, 'Robo-Z (BAG1)': 631}
FRIDA_VALUE, HAMM_VALUE = 0x800188B4, 0x800396E0


class StageBonusBridge(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.pre = kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.final = kids((ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes())
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()

    def body(self, game, row):
        return kids(game[row])[0][12:]

    def test_studio_stages_point_their_update_slot_at_the_callback(self):
        for name, at in (('Frida', FRIDA_VALUE), ('Hamm', HAMM_VALUE)):
            self.assertEqual(struct.unpack_from('<I', self.exe, 0x800+at-0x80010000)[0], bonus.ADDRESS, name)

    def test_generated_stages_point_their_update_slot_at_the_callback(self):
        import capoeira1_stage, gaso_stage, heat1_stage, hiro1_stage, kelly1_stage, kittyn1_stage, pinky_stage
        import robo1_stage, shorty1_stage, strike1_stage
        for module in (capoeira1_stage, gaso_stage, heat1_stage, hiro1_stage, kelly1_stage, kittyn1_stage, pinky_stage,
                       robo1_stage, shorty1_stage, strike1_stage):
            self.assertEqual(module.build()[1][bonus.UPDATE_SLOT], bonus.ADDRESS, module.__name__)

    def test_the_callback_requests_the_bonus_only_on_the_tick(self):
        for name, row in STAGES.items():
            body = self.body(self.pre, row)
            self.assertEqual(body[bonus.ADDRESS-BASE:bonus.ADDRESS-BASE+len(bonus.CODE)], bonus.CODE, name)
            for tick, want in ((0, 0), (1, 1)):
                c = cpu.CPU()
                c.blob(BASE, body)
                c.put(bonus.HYPE_VOICE_TICK, tick, 1)
                c.put(bonus.CUE_CHANGED, 1, 1)
                c.run(bonus.ADDRESS)
                self.assertEqual((c.get(bonus.BONUS_REQUEST, 1), c.get(bonus.BONUS_FLAG, 1)), (want, want), f'{name}, tick {tick}')
                self.assertEqual(c.get(bonus.CUE_CHANGED, 1), 0, f'{name}: no stage-event camera (2026-11-16)')

    def test_the_relink_moved_the_callback_with_the_globals(self):
        def address(words, hi, lo):
            return (((words[hi] & 0xFFFF) << 16)+struct.unpack('<h', struct.pack('<H', words[lo] & 0xFFFF))[0]) & 0xFFFFFFFF
        for name, row in STAGES.items():
            words = struct.unpack_from('<11I', self.body(self.final, row), bonus.ADDRESS-BASE)
            self.assertEqual(address(words, 0, 1), R.linked(bonus.HYPE_VOICE_TICK), name)
            self.assertEqual(address(words, 0, 2), R.linked(bonus.CUE_CHANGED), name)
            self.assertEqual(address(words, 4, 7), R.linked(bonus.BONUS_FLAG), name)
            self.assertEqual(address(words, 6, 8), R.linked(bonus.BONUS_REQUEST), name)


class HiroSmoke(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game = kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())

    def test_all_four_overlays_call_the_smoke_routines(self):
        for row, child, base in hiro_jp.OVERLAYS:
            dbi = kids(self.game[row])[child]
            size, bss = struct.unpack_from('<II', dbi, 4)
            self.assertEqual(bss, 0)
            body = dbi[12:12+size]
            target = struct.unpack_from('<I', body, hiro_jp.RETURN)[0]
            cave = (target & 0x3FFFFFF) << 2 | 0x80000000
            self.assertEqual(target >> 26, 2)
            self.assertGreaterEqual(cave-base, 0x50B8+0x181, 'the code must follow the old bss')
            tail = struct.unpack_from('<22I', body, cave-base)
            self.assertIn(hiro_jp.jal(base+hiro_jp.ANIMATE), tail)
            self.assertIn(hiro_jp.jal(base+hiro_jp.TEXTURE), tail)
            self.assertEqual(body[0x50B8:0x50B8+0x181], bytes(0x181), 'old bss must stay zero on disc')
            self.assertLess(base+size, {0x801CC510: 0x801D3B64, 0x801D3B64: 0x801DB1B8}[base], 'overlay window')


if __name__ == '__main__':
    unittest.main()
