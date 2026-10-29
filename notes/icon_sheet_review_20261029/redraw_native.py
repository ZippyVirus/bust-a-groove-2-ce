"""Native-resolution pixel drawings, with no source-image resampling."""
from pathlib import Path
import json
import numpy as np
from PIL import Image, ImageDraw
from prepare_sheet import ROOT, BASE, BLANK, WHITE, BG, box

INK = (140, 140, 140, 255)
PAPER = (247, 247, 255, 255)
EDGE = (181, 181, 189, 255)

def stage():
    im = Image.new('RGBA', (40,24), PAPER)
    return im, ImageDraw.Draw(im)

def stroke(draw, points, width=1):
    draw.line(points, fill=INK, width=width)

def pander():
    im, d = stage()
    # Small left ear and tall right ear, both solid silhouettes with a glint.
    d.polygon([(11,10),(10,8),(10,6),(11,5),(13,6),(14,8),(13,10)], fill=INK)
    d.point((11,7), fill=PAPER)
    d.polygon([(20,8),(20,5),(22,2),(24,1),(26,2),(26,5),(24,8)], fill=INK)
    stroke(d,[(23,3),(22,5)],1)
    d.point((24,3),fill=PAPER)
    # Rounded head and forward muzzle.
    stroke(d,[(11,10),(8,10),(6,11),(5,13),(6,16),(8,18),(11,20),
              (16,21),(20,20),(22,18)],1)
    stroke(d,[(13,8),(16,7),(19,8),(22,10),(26,10)],1)
    stroke(d,[(31,10),(33,11),(34,13),(34,15),(32,17),(29,18),(27,17)],1)
    d.ellipse((25,9,31,12),fill=INK)
    d.point((28,9),fill=PAPER)
    d.ellipse((12,9,14,11),fill=INK)
    # Smile, projecting cheek and tongue.
    stroke(d,[(24,15),(25,17),(28,18),(28,19),(26,21),(23,22),
              (21,21),(21,19)],1)
    stroke(d,[(24,19),(24,21)],1)
    d.point((7,9),fill=EDGE)
    return im

def sushi():
    im, d = stage()
    # Cylinder is a flat filled silhouette. Top details are intentional clusters.
    d.rectangle((8,6,26,14),fill=INK)
    d.ellipse((8,11,26,17),fill=INK)
    d.ellipse((8,2,26,9),fill=PAPER,outline=INK,width=1)
    stroke(d,[(13,5),(15,4),(20,4),(22,5),(21,7),(18,7),(17,6),(19,5)],1)
    d.point((11,5),fill=INK)
    d.point((23,6),fill=INK)
    # Broad reflections, rather than scattered light pixels.
    stroke(d,[(10,9),(10,13)],1)
    stroke(d,[(10,9),(12,9)],1)
    d.rectangle((10,10,10,13),fill=PAPER)
    d.rectangle((11,9,12,10),fill=PAPER)
    # Two clean chopstick diagonals, deliberately separated.
    stroke(d,[(9,20),(30,18),(34,19)],1)
    stroke(d,[(11,22),(35,21)],1)
    return im

def burger_dog():
    im, d = stage()
    # Forehead curls and swept-back hair form one connected contour.
    stroke(d,[(6,12),(6,8),(8,7),(10,9),(11,5),(13,3),(16,3),
              (19,5),(20,3),(23,2),(26,3),(27,6),(30,5),(32,6),
              (33,9),(36,9)],1)
    stroke(d,[(10,10),(12,7),(15,6),(18,7)],1)
    stroke(d,[(19,7),(21,5),(24,5),(25,7)],1)
    # Long muzzle and lower jaw face left.
    stroke(d,[(6,12),(3,12),(3,15),(4,18),(7,20),(12,21),
              (18,20),(22,21),(27,20),(30,18),(31,15),(31,12)],2)
    d.rectangle((3,11,5,13),fill=INK)
    d.point((7,14),fill=INK)
    stroke(d,[(13,11),(15,10),(17,10),(18,12)],1)
    stroke(d,[(11,12),(11,14)],1)
    # Open grin and a separate tooth line preserve the expression at this size.
    stroke(d,[(16,16),(20,16),(23,13),(25,12),(27,13),(27,17),
              (25,19),(22,19),(19,18),(16,16)],1)
    stroke(d,[(23,14),(23,17)],1)
    stroke(d,[(25,13),(25,16)],1)
    return im

def twins():
    im, d = stage()
    # Two 14-pixel faces with equal outer margins, a four-pixel gap and
    # matching antenna, face and tongue baselines.
    for x in (4,22):
        d.ellipse((x+5,1,x+8,4),outline=INK,width=1)
        stroke(d,[(x+6,4),(x+6,6)],1)
        stroke(d,[(x+6,5),(x+3,7),(x+1,10),(x,13),(x+1,16),
                  (x+4,18),(x+9,18),(x+12,16),(x+13,13),
                  (x+12,10),(x+10,7),(x+7,5)],1)
        stroke(d,[(x+2,11),(x+3,9),(x+5,9),(x+6,11)],1)
        stroke(d,[(x+8,11),(x+9,9),(x+11,10)],1)
        stroke(d,[(x+4,11),(x+4,13)],1)
        stroke(d,[(x+9,11),(x+9,13)],1)
        stroke(d,[(x+3,15),(x+5,16),(x+9,16),(x+11,15)],1)
        stroke(d,[(x+5,17),(x+5,20),(x+6,21),(x+8,21),
                  (x+9,20),(x+9,17)],1)
    return im

def hiro():
    im, d = stage()
    # Individually drawn, tilted block letter silhouettes. Interior counters
    # stay open rather than dissolving into resampling speckles.
    h = [(3,5),(9,3),(11,9),(15,8),(14,2),(20,2),(23,20),
         (17,21),(16,15),(12,16),(13,21),(7,21),(3,5)]
    k = [(20,3),(26,4),(26,9),(31,5),(37,7),(31,13),(36,20),
         (29,21),(25,16),(25,21),(19,20),(20,3)]
    d.polygon(h,fill=PAPER)
    stroke(d,h,1)
    d.polygon(k,fill=PAPER)
    stroke(d,k,1)
    # Short, connected pen accents follow the source badge's energetic frame.
    stroke(d,[(1,8),(1,11),(3,12)],1)
    stroke(d,[(33,2),(36,3)],1)
    return im

DRAWINGS = {15:pander,16:sushi,17:burger_dog,18:twins,20:hiro}

def main():
    output = BASE.copy()
    metrics = {}
    for n, draw in DRAWINGS.items():
        glyph = np.array(draw())
        tile = np.array(BLANK).copy()
        tile[:24,:40][WHITE[:24,:40]] = glyph[WHITE[:24,:40]]
        im = Image.fromarray(tile)
        output.paste(im,box(n)[:2])
        mask = WHITE & np.any(tile[:,:,:3] != BG,axis=2)
        yy,xx=np.where(mask)
        metrics[n] = {'bounds':[int(xx.min()),int(yy.min()),int(xx.max()+1),int(yy.max()+1)],
                      'art_colors':np.unique(glyph.reshape(-1,4),axis=0).tolist()}
    expected=np.unique(np.array(Image.open(ROOT/'palette_input/palette.png')).reshape(-1,4),axis=0)
    before,after=np.array(BASE),np.array(output)
    allowed=np.zeros(after.shape[:2],bool)
    for n in DRAWINGS:
        x0,y0,x1,y1=box(n)
        allowed[y0:y1,x0:x1]=True
    assert np.array_equal(before[~allowed],after[~allowed])
    assert set(map(tuple,np.unique(after.reshape(-1,4),axis=0))) <= set(map(tuple,expected))
    assert metrics[18]['bounds'] == [4,1,36,22]
    output.save(ROOT/'BAG2_Icons_Updated.png')
    output.resize((712,896),Image.Resampling.NEAREST).save(ROOT/'BAG2_Icons_Updated_Preview.png')
    report={'method':'Native 40x24 pixel drawings with integer-coordinate contours',
            'art_resampling':False,'dithering':False,'palette_exact':True,
            'unchanged_other_tiles':True,'implemented':False,'icons':metrics}
    (ROOT/'review_native_redraw.json').write_text(json.dumps(report,indent=2))
    print(json.dumps(report,indent=2))

if __name__=='__main__':
    main()
