import sys
sys.path.insert(0,'tools')
import hamm_assets as h
from PIL import Image,ImageDraw
k=h.f.kids(h.decompress((h.f.BAG1/'DFS1/SELECT_E.BPE').read_bytes()))
can=Image.new('RGB',(700,((len(k)+6)//7)*130),(70,70,70));d=ImageDraw.Draw(can)
for i,c in enumerate(k):
    try:
        im=h.tim_to_images(c)[0];im.thumbnail((90,105));x=i%7*100;y=i//7*130
        can.paste(im,(x,y),im);d.text((x,y+105),str(i),fill='white')
    except Exception:pass
can.save('notes/hamm_port/select_sheet.png')
