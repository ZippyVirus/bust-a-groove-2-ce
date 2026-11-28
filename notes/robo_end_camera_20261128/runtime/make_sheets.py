"""Contact sheets committed with the handoff (raw frames stay in out/, untracked): python make_sheets.py"""
import os
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', 'sheets'); os.makedirs(OUT, exist_ok=True)
BETA = r'C:\workspace\beta-fixes-20261127\notes\beta_fixes_20261127\runtime\out\bdog_gold_25'
RUNS = {  # name: (folder, frame numbers)
    'before_base_s25_bdog_gold': (BETA, (1, 4, 5, 6, 7, 8, 9, 12)),
    'base_s25_tiny_wins_fever': (os.path.join(HERE, 'out', 'base_s25_tiny_wins'), range(3, 15)),
    'robocam1_eighth_scale_not_drawn': (os.path.join(HERE, 'out', 'fix1_bdog_gold_25'), (4, 5, 6, 7)),
    'exp_quarter_scale': (os.path.join(HERE, 'out', 'exp4_bdog_gold_25'), (3, 4, 5)),
    'robocam3_s25_no_giant_too_close': (os.path.join(HERE, 'out', 'fix3_s25_no_giant'), range(4, 12)),
    'final_s25_tiny_wins': (os.path.join(HERE, 'out', 'fix5_s25_tiny_wins'), range(3, 13)),
    'final_s25_giant_wins': (os.path.join(HERE, 'out', 'fix5_s25_giant_wins'), range(3, 13)),
    'final_s25_two_giants': (os.path.join(HERE, 'out', 'fix5_s25_two_giants'), range(3, 13)),
    'final_s25_no_giant': (os.path.join(HERE, 'out', 'fix5_s25_no_giant'), range(3, 13)),
    'robocam3_s11_columbo': (os.path.join(HERE, 'out', 'fix3_s11_columbo'), range(3, 14)),
    'robocam3_s11_two_giants': (os.path.join(HERE, 'out', 'fix3_s11_two_giants'), range(3, 14)),
    'robocam1_s11_columbo1g': (os.path.join(HERE, 'out', 'ce_columbo1g_gold_11'), range(4, 13)),
}
for name, (folder, frames) in RUNS.items():
    files = sorted(f for f in os.listdir(folder) if f.endswith('.png') and f[-6:-4].isdigit())
    pick = [f for f in files if int(f[-6:-4]) in frames][:12]
    ims = [Image.open(os.path.join(folder, f)) for f in pick]
    w, h = ims[0].size
    ims = [im.crop((0, int(h * .22), w, int(h * .78))) for im in ims]; h2 = ims[0].height
    cols = 4; rows = (len(ims) + cols - 1) // cols
    s = Image.new('RGB', (w * cols, h2 * rows))
    for k, im in enumerate(ims): s.paste(im, ((k % cols) * w, (k // cols) * h2))
    s = s.resize((s.width * 2 // 5, s.height * 2 // 5))
    s.save(os.path.join(OUT, name + '.jpg'), quality=80)
    print(name, len(pick), s.size)
