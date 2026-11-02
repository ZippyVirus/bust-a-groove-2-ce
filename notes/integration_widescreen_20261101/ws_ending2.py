from ws_common import *
import statistics
drv.boot(speed=2); turn_on()
drv.options_row(4); drv.tap('Cross', 1.0); drv.options_row(1); drv.tap('Cross', 1.5)
drv.tap('Cross', 1.0); drv.tap('Cross', 1.0); print('state', drv.state(), 'flag', hex(flag()), flush=True)
assert drv.state() == 27
def measure(n):
    p = OUT/f'{n}.png'; call('take_screenshot', path=str(p))
    for _ in range(40):
        try:
            full = Image.open(p).convert('RGB'); break
        except OSError: time.sleep(.05)
    W, H = full.size; a = H*4//3; pic = full.crop(((W-a)//2, 0, (W+a)//2, H)); im = pic.convert('L'); A = im.size[0]
    def m(x0, x1):
        c = im.crop((int(A*x0), 0, int(A*x1), H)).resize((16, 16))
        return round(sum(c.tobytes())/256, 1)
    pic.resize((H*16//9, H)).save(OUT/f'{n}_16x9.png'); p.unlink(missing_ok=True)
    return dict(n=n, t=round(time.monotonic()-start, 2), left=m(0, .1), mid=m(.3, .7), right=m(.9, 1))
call('set_speed', speed=3); start = time.monotonic()
while time.monotonic()-start < 105:
    assert drv.state() == 27, ('ended early', time.monotonic()-start)
    time.sleep(1)
call('set_speed', speed=1); print('normal speed from', round(time.monotonic()-start), flush=True)
rows = []; black = i = 0
while black < 8 and time.monotonic()-start < 330:
    r = measure(f'f{i:04d}'); r['state'] = drv.state(); rows.append(r); i += 1
    black = black+1 if max(r['left'], r['mid'], r['right']) < 1 else 0
(OUT/'ending_fade.json').write_text(json.dumps(rows)+'\n')
print(len(rows), 'frames; final state', rows[-1]['state'], 'black run', black, flush=True)
