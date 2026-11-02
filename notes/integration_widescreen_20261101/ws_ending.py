from ws_common import *
import statistics
drv.options_row(1); drv.tap('Cross', 1.5); snap('30_ending_select'); print('state', drv.state())
drv.tap('Cross', 1.0); snap('31_after_cross'); print('state', drv.state())
drv.tap('Cross', 1.0); snap('32_after_cross2'); print('state', drv.state())
call('set_speed', speed=3)
rows = []; start = time.monotonic(); i = 0; first = drv.state()
while time.monotonic()-start < 420:
    n = f'e{i:03d}'; p = OUT/f'{n}.png'; call('take_screenshot', path=str(p))
    for _ in range(40):
        try:
            im = Image.open(p).convert('L'); break
        except OSError: time.sleep(.1)
    W, H = im.size; a = H*4//3; im = im.crop(((W-a)//2, 0, (W+a)//2, H))
    A = im.size[0]
    m = lambda x0, x1: statistics.mean(im.crop((int(A*x0), 0, int(A*x1), H)).resize((16, 16)).getdata())
    st = drv.state(); rows.append(dict(i=i, state=st, left=round(m(0, .1), 1), mid=round(m(.3, .7), 1), right=round(m(.9, 1), 1)))
    i += 1
    if st != first and i > 5: break
    time.sleep(.5)
(OUT/'ending_rows.json').write_text(json.dumps(rows)+'\n')
print(len(rows), 'samples; last state', rows[-1]['state'], 'flag', hex(flag()))
call('set_speed', speed=1)
for r in rows[-40:]: print(r)
