"""Capture the variant number at normal speed on both players' panels (fixture image)."""
import os, sys
from pathlib import Path
os.environ['BAG2CE_CANDIDATE'] = str(Path(__file__).resolve().parents[3] / 'BAG2_build/tests/css_variants_fixture')
from css import *
import time
boot(speed=2); two_player(); time.sleep(1)
call('set_speed', speed=1)
tap('R1', .05, 0); tap('R1', .05, 1)
snap('number_color_both')
time.sleep(1.05); snap('number_color_fading')
