"""Contact sheet of shots (NEW CE test helper).  python sheet.py out.jpg a.png b.png ..."""
import sys
from PIL import Image
ims = [Image.open(p).convert('RGB').resize((480, 494)) for p in sys.argv[2:]]
cols = min(4, len(ims)); rows = (len(ims) + cols - 1) // cols
s = Image.new('RGB', (480 * cols, 494 * rows))
for k, im in enumerate(ims):
    s.paste(im, (480 * (k % cols), 494 * (k // cols)))
s.save(sys.argv[1], quality=80)
