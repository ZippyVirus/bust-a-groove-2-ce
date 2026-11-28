"""Static facts for the retail beat clock (read-only inputs, untouched USA retail).

usage: python -I xa_chart_facts.py <payload_dir>
  <payload_dir> holds e4.ovl and e242_0.ovl written by notes/vanilla_lifecycle_20261125/static/extract.py.
Prints: the XA file-name, track-length and track-volume tables (exe), the per-channel sector counts of the four
BUST2_0n.XA files (2336-byte sectors, subheader file/channel/submode/coding), the Fever chart (exe 8004F274, chart
table index 12) and Shorty's chart (stage kind 5, g_ChartTable[5] = 801E3EF0 in entry 242 child 0), with the beat
times Chart_Load 8009999C would compute (BeatTimes[i] = h0 + (h2/2 + i*h1) / h2, 0x1B0 entries).
"""
import sys, struct, hashlib, collections, os

USA = r'C:/Bust a Groove 2 CE/extracted/USA'
EXE = open(os.path.join(USA, 'SLUS_011.59'), 'rb').read()
pay = sys.argv[1]


def rd(a, n):
    o = a - 0x80010000 + 0x800
    return EXE[o:o + n]


def sha(b):
    return hashlib.sha256(b).hexdigest()


print('SLUS_011.59 sha256', sha(EXE))
names = struct.unpack('<4I', rd(0x80056B78, 16))
print('g_XaFileNames 80056B78:', [rd(p, 24).split(b'\0')[0].decode() for p in names])
L = struct.unpack('<32H', rd(0x80056B88, 64))
V = list(rd(0x80056BC8, 32))
print('track  file          ch  len_s(80056B88)  vol(80056BC8)')
for t in range(32):
    print('%5d  BUST2_%02d.XA   %d   %5d            %3d' % (t, t // 8 + 1, t & 7, L[t], V[t]))

print('\nXA channel scan (audio sectors per channel; double speed = 150 sectors/s, 8 channels -> 18.75/s each)')
for fi in range(4):
    n = 'BUST2_%02d.XA' % (fi + 1)
    d = open(os.path.join(USA, 'XA', n), 'rb').read()
    S = 2336
    cnt = collections.Counter(); last = {}
    for i in range(len(d) // S):
        f, c, sm, cd = d[i * S:i * S + 4]
        if sm & 4:
            cnt[c] += 1; last[c] = i
    print('%s size=%d sha256=%s' % (n, len(d), sha(d)))
    for c in sorted(cnt):
        t = fi * 8 + c
        print('  ch%d track%2d audio_sectors=%5d last_sector=%5d ~%.1f s   table %d s' % (c, t, cnt[c], last[c], cnt[c] / 18.75, L[t]))


def chart(label, data, base, p):
    h = struct.unpack_from('<4h', data, p - base)
    q = p + 8; secs = []
    while True:
        w = struct.unpack_from('<H', data, q - base)[0]; q += 2
        if w & 0x8000:
            break
        secs.append(w)
    half = int(h[2] / 2)
    bt = [h[0] + (half + i * h[1]) // h[2] for i in range(0x1B0)]
    print('\n%s chart at %08X: h0 first-beat frame=%d h1 duration=%d h2 total beats=%d h3 intro beats=%d'
          % (label, p, *h))
    print('  frames/beat %.4f (%.2f BPM at 60 ticks/s)' % (h[1] / h[2], 3600 * h[2] / h[1]))
    print('  sections (type:beats):', ' '.join('%d:%d' % (s >> 8, s & 0xFF) for s in secs), ' sum', sum(s & 0xFF for s in secs))
    print('  BeatTimes[0..8]', bt[:9])
    if h[3] > 0:
        print('  g_BeatAheadIndex reaches h3=%d when clock + 4 >= BeatTimes[%d] = %d -> step 2 -> 3 at clock >= %d'
              % (h[3], h[3] - 1, bt[h[3] - 1], bt[h[3] - 1] - 4))
    else:
        print('  h3 = 0: Match_WaitBeatIndex moves step 2 -> 3 on its first call')
    print('  BeatTimes[h2-1=%d] = %d, BeatTimes[h2=%d] = %d (song-end trigger)' % (h[2] - 1, bt[h[2] - 1], h[2], bt[h[2]]))
    print('  BarFrames0 = BT[4]-BT[0] = %d, BarJudgeOffset0 = BT[3]-BT[0] = %d' % (bt[4] - bt[0], bt[3] - bt[0]))


exe_base = 0x80010000
chart('Fever (table index 12, exe)', EXE[0x800:], exe_base, struct.unpack('<I', rd(0x8004F280 + 48, 4))[0])
st = open(os.path.join(pay, 'e242_0.ovl'), 'rb').read()
print('\ne242_0.ovl sha256', sha(st))
chart('Shorty (stage kind 5, e242/0)', st, 0x801DB1B8, struct.unpack('<I', rd(0x8004F280 + 20, 4))[0])
print('\ng_ChartTable 8004F280[0..12]:', [hex(x) for x in struct.unpack('<13I', rd(0x8004F280, 52))])
print('g_StageInit 80055F98[5] =', hex(struct.unpack('<I', rd(0x80055F98 + 20, 4))[0]), '(Shorty init 801E2E14 -> kind 5)')
print('Practice stage remap 80052E14[stage-12] for stages 12..15:', list(rd(0x80052E14, 4)))

