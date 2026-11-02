"""Cold-boot the test image on the private emulator, skip to the title, open Options and turn
TWEAKS > WIDESCREEN ON through the menu (RAM only; nothing is saved). Ends on the Options main
page with the cursor on TWEAKS. Verifies the setting byte. Usage: python setup_on.py"""
import subprocess
import sys
from pathlib import Path

DS = [sys.executable, str(Path(__file__).resolve().parent / 'ds.py')]


def ds(*args):
    out = subprocess.run(DS + list(args), check=True, capture_output=True, text=True).stdout
    return out.strip()


ds('boot')
ds('keys', '-:240 Start:20 -:150 Start:20 -:150 X:1 -:700'.replace('X:1 ', ''))  # logos, movie
ds('keys', '-:200 Up:25 -:80')                                                   # title -> options
ds('keys', 'Cross:20 -:200 Down:10 -:15 Down:10 -:15 Down:10 -:40 Cross:15 -:200')  # TWEAKS
ds('keys', 'Down:10 -:20 Down:10 -:20 Down:10 -:30 Cross:12 -:50 Down:12 -:25 Cross:12 -:50')
flag = ds('read', '0x8005495D', '1')
print(flag)
ds('keys', 'Triangle:12 -:150')
print(ds('shot', 'setup_on'))
