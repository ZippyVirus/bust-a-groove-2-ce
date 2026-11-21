import sys, glob
from PIL import Image, ImageDraw
files = sorted(glob.glob(sys.argv[1] + '/f*.png'))
cols = int(sys.argv[3]) if len(sys.argv) > 3 else 6
ims = [Image.open(f).convert('RGB') for f in files]
w, h = 256, 192
rows = (len(ims) + cols - 1) // cols
sheet = Image.new('RGB', (cols * w, rows * (h + 12)), (0, 0, 0))
d = ImageDraw.Draw(sheet)
for i, (f, im) in enumerate(zip(files, ims)):
    x, y = (i % cols) * w, (i // cols) * (h + 12)
    sheet.paste(im.resize((w, h)), (x, y + 12))
    d.text((x + 2, y), f.replace('\\', '/').split('/')[-1], fill=(255, 255, 0))
sheet.save(sys.argv[2])
