"""Task-owned DuckStation for the 1P select C task (notes/select_1p_c_20261104). Never touches 2346.
    python own_emulator.py setup RUNTIME_DIR PORT   copy the portable runtime, private card and settings
Launching and stopping are separate so that the PID can be recorded and checked."""
import os
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SOURCE = Path(r'C:/Bust a Groove 2 CE/tools/duckstation-windows-x64-release')   # installed project runtime (ignored, primary checkout)
USER = Path(os.environ['USERPROFILE'])/'OneDrive/Documents/DuckStation'
CARD = Path(r'C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')


def setup(runtime, port):
    runtime = Path(runtime)
    if not (runtime/'portable.txt').exists():
        shutil.copytree(SOURCE, runtime, dirs_exist_ok=True)
        (runtime/'portable.txt').write_text('')
        shutil.copytree(USER/'bios', runtime/'bios', dirs_exist_ok=True)
    text = (USER/'settings.ini').read_text(encoding='utf-8', errors='replace')
    text = re.sub(r'(?m)^MCPServerPort\s*=.*\n?', '', text)
    if 'EnableMCPServer = true' not in text:
        raise SystemExit('settings.ini has no EnableMCPServer = true')
    text = text.replace('EnableMCPServer = true', f'EnableMCPServer = true\nMCPServerPort = {port}')
    text = re.sub(r'(?m)^(RecursivePaths|Paths)\s*=.*\n?', '', text)
    (runtime/'settings.ini').write_text(text, encoding='utf-8')
    (runtime/'memcards').mkdir(exist_ok=True)
    private = runtime/'memcards/BAG2CE_select1p.mcd'
    if not private.exists():
        shutil.copy2(CARD, private)                       # copied from, never written to
    (runtime/'gamesettings').mkdir(exist_ok=True)
    (runtime/'gamesettings/SLUS-01159.ini').write_text(
        '[MemoryCards]\nCard1Type = Shared\nCard1Path = ' + str(private.resolve()) + '\nCard2Type = None\n')
    print('runtime ready', runtime, 'port', port, 'card', private)


if __name__ == '__main__':
    setup(sys.argv[2], int(sys.argv[3]))
