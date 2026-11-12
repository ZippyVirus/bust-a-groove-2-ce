"""A/B for the campaign hang: python camp_ab.py <normal|mix> <image dir> <family name>"""
import os, sys, time
mode_name, image, who = sys.argv[1], sys.argv[2], sys.argv[3]
os.environ['BAG2CE_CANDIDATE'] = image
sys.argv = ['mix_rt.py', 'none']
exec(open('mix_rt.py', encoding='utf-8').read().split("\nif MODE == 'vs1':")[0])
boot(speed=2); one_player(); time.sleep(1)
pick(who, 0)
tap('Cross', .6, 0)
for _ in range(10):
    if cursor_state(0)['state'] == 2: break
    time.sleep(.2)
if mode_name == 'mix': tap('Down', .4, 0)
tap('Cross', .8, 0)
end = time.monotonic() + 70; last = None
while time.monotonic() < end:
    s = read(STATE)
    if s != last: print(round(70 - (end - time.monotonic()), 1), 'state', s, flush=True); last = s
    if s == 19: break
    time.sleep(.3)
print('RESULT', mode_name, who, os.path.basename(image), 'state', read(STATE), 'mode', read(0x8005FBBC, 1),
      'players', read(0x8005FB90, 4, signed=True), read(0x8005FB94, 4, signed=True))
shot(f'ab_{mode_name}_{who[:5]}_{os.path.basename(image)}', SHOTS)
