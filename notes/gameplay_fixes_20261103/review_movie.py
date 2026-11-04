"""Offline contact sheet from an actual native capture; no emulator control."""
import sys,subprocess,json
from pathlib import Path
from PIL import Image,ImageDraw
ROOT=Path(__file__).resolve().parents[2]
FF=ROOT/'BAG2_build/generated/video_tools/imageio_ffmpeg/binaries/ffmpeg-win-x86_64-v7.1.exe'
folder=Path(sys.argv[1]).resolve()
source=folder/'full_match.mp4'
times=[float(x) for x in sys.argv[2:]] or [10,30,50,70,90,110,130,150]
sheet=Image.new('RGB',(640*2,390*((len(times)+1)//2)))
for i,t in enumerate(times):
 p=folder/f'review_{t:g}.png'
 subprocess.run([str(FF),'-loglevel','error','-y','-ss',str(t),'-i',str(source),'-frames:v','1',str(p)],check=True)
 im=Image.open(p).convert('RGB');im.thumbnail((640,360))
 x=(i%2)*640;y=(i//2)*390
 sheet.paste(im,(x,y+24));ImageDraw.Draw(sheet).text((x+8,y+5),f'{t:g} seconds',fill='white')
sheet.save(folder/'review_sheet.jpg')
print(folder/'review_sheet.jpg')
