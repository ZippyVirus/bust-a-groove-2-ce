"""From the BAG1 title (PUSH START BUTTON): 2PLAYER GAME, Gas-O on P1, a victim on P2, stage = P1's.

    python to_match.py [P2_MOVES]     e.g. Left (Heat, from P2's start on Frida), Down+Right (Pinky)

Select grid (row 0: Heat Frida Strike Hamm Kelly; row 1: Shorty Hiro Pinky Gas-O Kitty-N); P1 starts
on Heat, P2 on Frida.
"""
import sys, time
from b1 import *
from b1 import _session

moves = sys.argv[1].split('+') if len(sys.argv) > 1 else ['Left']
# from MODE SELECT (cursor on 1PLAYER GAME)
tap('Down', .5); tap('Cross', 9)
for b in ('Down', 'Right', 'Right', 'Right'):
    tap(b, .4)
for b in moves:
    tap(b, .4, slot=1)
tap('Cross', .6); tap('Cross', 1.5, slot=1)
tap('Cross', 2)
shot('to_match')
_session[0].close()
