"""Character theme under the ending backstory (NEW CE generator, 2026-11-06).

REMOVED 2026-11-11 (GAIN = 0, reason below at GAIN): the clips now carry narration only.

User request (2026-11-06): in the ten character endings with a backstory (Heat, Strike, Comet, Tsutomu, Kelly,
Shorty, Kitty-N, Hiro, Bi-O, Capoeira) the character's theme plays at 50% volume under James's narration,
starting when the ending cuts from the studio to the backstory and fading out when it cuts back to James and
the character; Comet, Shorty, Kitty-N and Kelly follow TWEAKS > SOUNDTRACK (US/JP).

Why the audio is mixed offline: the ending's music list (decomp/endings/README.md, "Music list") streams one
XA channel at a time from CD (Xa_Play 80035760), so a second song cannot run beside the narration. Each
backstory clip (BUST2E07..E23 odd / E08..E22 even) is decoded, the theme segment for its place on the
ending's own timeline is added (theme time = ending timer - first backstory request), the clip is extended
with theme-only audio up to its successor's request, and it is re-encoded (4-bit stereo 37.8 kHz XA ADPCM,
own encoder below, no external tool). The return clip (E03/E04) gets the fade's tail in its first seconds;
the rest of it keeps its original sectors.

Theme level: 0.5 x the theme's own in-game level, i.e. 0.5 * vol[theme] / vol[clip] (volume table
80048E70, both applied by Xa_ApplyTrackVolume 80035BE0). Where narration plus theme would clip, only the theme
is pulled down (smoothed, look-ahead), so James is never altered.

Soundtrack select: JP mixes live in otherwise silent channels: Comet (ch 2) -> ch 6 of the same odd file
(+4), Kelly/Shorty/Kitty-N (ch 4/5/7) -> the same channel of the next (even) file (+8). Ending code in
Stage Play (studio plan below) adds that offset to every music-list track >= 32 whose channel's soundtrack
bit (8004F687: 1 Kitty-N, 2 Kelly, 4 Shorty, 8 Comet) is set. Tracks of those characters that carry no
theme (opening E01, after-credits E05) are copied unchanged, and Capoeira's ch-2 tracks on even files are
copied to ch 6 of the same file because the Comet bit also moves them.

    python tools/ending_themes.py          # build: writes BAG2_build/generated/ending_themes/BUST2Exx.XA
    python tools/ending_themes.py plan     # Studio plan tools/assets/ending_themes/studio_edits.json
    python tools/ending_themes.py wav DIR  # decoded mixes as WAV for listening
"""
import hashlib
import json
import math
import struct
import sys
import wave
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from xa_split import decode_sector  # noqa: E402

XA_DIR = ROOT / 'extracted/USA/XA'
OUT = ROOT / 'BAG2_build/generated/ending_themes'
PLAN = ROOT / 'tools/assets/ending_themes/studio_edits.json'
EDITS = ROOT / 'patches/ghidra/edits.json'
WORKSPACE = ROOT / 'BAG2_build/generated/ghidra/workspace.json'

SECTOR, PAYLOAD, SPS, RATE = 2336, 2304, 2016, 37800     # SPS: stereo frames per sector
CHARS = (0, 1, 2, 3, 4, 5, 7, 8, 9, 10)                   # endings with a backstory
SOUNDTRACK_BIT = {7: 1, 4: 2, 5: 4, 2: 8}                 # theme track / channel -> 8004F687 bit
JP_OFFSET = {2: 4, 4: 8, 5: 8, 7: 8}                       # ending track channel -> JP copy offset
# Theme removed 2026-11-11 (user): every scene change reads the next CG/text bank synchronously from the one
# CD drive (EndingBank_Load 80091F50), so the XA stream, and the theme mixed into it, stops for about a second
# at each change. One drive cannot stream XA during a data read, so the gap cannot be closed; the user chose to
# remove the theme. GAIN 0 keeps the clip layout, lengths and soundtrack copies (no Studio change) and writes
# narration only; the extensions after each line are silence. Set 0.5 to bring the theme back.
GAIN = 0.0                                                 # theme level relative to its in-game level
MARGIN = 0.75                                              # s past the successor's request (it stops us)
FADE_PRE, FADE_POST = 1.0, 2.0                              # s around the cut back to the studio
LIMIT = 31000                                              # peak for narration + theme
LEN_TABLE, VOL_TABLE = 0x80048CB0, 0x80048E70              # CE 224-entry XA tables (Main Executable)
# Stage Play: music-list play (80092AFC Xa_Stop; 80092B04 lw v0, list; 80092B08 nop; 80092B0C lw s0, 4(v0);
# 80092B10 jal Xa_ApplyTrackVolume). 80092B08 becomes jal SWAP (delay slot = the track load);
# SWAP lives in 800926C8..80092707, unreachable since the CE pointer-table init (80092540) jumps to 80092708.
CALL_SITE, SWAP = 0x80092B08, 0x800926C8
SOUNDTRACK_BYTE = 0x8004F687                               # Studio address; the relink moves it
GEN = 1                                                    # bump to invalidate cached outputs


def edc(b, _t=[]):
    if not _t:
        for i in range(256):
            e = i
            for _ in range(8):
                e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
            _t.append(e)
    e = 0
    for x in b:
        e = (e >> 8) ^ _t[(e ^ x) & 0xFF]
    return e


# ------------------------------------------------------------------------------------------------
# XA files and decoding
class XaFile:
    def __init__(self, n):
        self.n = n
        self.data = (XA_DIR / name_of(n)).read_bytes()
        self.count = len(self.data) // SECTOR

    def sector(self, i):
        return self.data[i * SECTOR:(i + 1) * SECTOR]

    def audio(self, ch):
        """The channel's audio sectors (contiguous from slot 0, checked)."""
        idx = [i for i in range(ch, self.count, 8) if self.data[i * SECTOR + 1] == ch and self.data[i * SECTOR + 2] & 4]
        if idx != list(range(ch, ch + 8 * len(idx), 8)):
            raise ValueError(f'{name_of(self.n)} ch {ch}: audio sectors are not contiguous from slot 0')
        for i in idx:
            if self.data[i * SECTOR + 3] != 1:
                raise ValueError(f'{name_of(self.n)} ch {ch}: not 4-bit stereo 37.8 kHz')
        return [self.sector(i) for i in idx]


def name_of(file_index):
    """XA table file index (track >> 3) -> disc name: 0..3 BUST2_0x, 4..27 BUST2E01..E24."""
    return f'BUST2_0{file_index + 1}.XA' if file_index < 4 else f'BUST2E{file_index - 3:02d}.XA'


def decode(sectors):
    state = [[0, 0], [0, 0]]
    out = []
    for s in sectors:
        l, r = decode_sector(s[8:8 + PAYLOAD], True, state)
        out.append(np.stack((l, r), axis=1))
    return np.concatenate(out).astype(np.int32) if out else np.zeros((0, 2), np.int32)


# ------------------------------------------------------------------------------------------------
# Encoder: 4-bit XA ADPCM, per 28-sample block the best of 4 filters x 2 shifts, quantised against the
# decoder's own reconstruction (bit-exact with decode_sector). Lanes (clip channels) run side by side.
POS = np.array([0, 60, 115, 98], np.int64)
NEG = np.array([0, 0, -52, -55], np.int64)


def encode_lanes(lanes):
    """lanes: list of int16-range 1-D arrays, length a multiple of 4032 (one sector's 2016 samples x 2?
    no: per channel 2016 samples = 72 blocks). Returns list of (params u8[nblocks], nibbles s8[nblocks, 28])."""
    order = sorted(range(len(lanes)), key=lambda i: -len(lanes[i]))
    nb = [len(lanes[i]) // 28 for i in order]
    width = len(order)
    X = np.zeros((width, nb[0] * 28 if nb else 0), np.int64)
    for k, i in enumerate(order):
        X[k, :len(lanes[i])] = lanes[i]
    params = np.zeros((width, nb[0] if nb else 0), np.uint8)
    nibs = np.zeros((width, nb[0] if nb else 0, 28), np.int8)
    s1 = np.zeros(width, np.int64)
    s2 = np.zeros(width, np.int64)
    in1 = np.zeros(width, np.int64)
    in2 = np.zeros(width, np.int64)
    filt = np.repeat(np.arange(4), 2)[None, :]               # 8 candidates: (filter, shift option)
    P, N = POS[filt], NEG[filt]
    active = width
    for b in range(nb[0] if nb else 0):
        while active and nb[active - 1] <= b:
            active -= 1
        w = active
        x = X[:w, b * 28:(b + 1) * 28]
        # Shift estimate per filter from the input's own prediction residual.
        prev = np.concatenate((in2[:w, None], in1[:w, None], x), axis=1)
        est = []
        for f in range(4):
            pred = (prev[:, 1:-1] * POS[f] + prev[:, :-2] * NEG[f] + 32) >> 6
            est.append(np.abs(x - pred).max(axis=1))
        est = np.stack(est, axis=1)                         # w x 4
        need = np.maximum(est, 1)
        # largest shift s with max residual <= 7 * 2^(12-s)  ->  s = 12 - ceil(log2(need / 7))
        s = 12 - np.ceil(np.log2(need / 7.0)).astype(np.int64)
        s = np.clip(s, 0, 12)
        shifts = np.stack((s, np.clip(s - 1, 0, 12)), axis=2).reshape(w, 8)
        a1 = np.repeat(s1[:w, None], 8, axis=1)
        a2 = np.repeat(s2[:w, None], 8, axis=1)
        err = np.zeros((w, 8), np.int64)
        q = np.zeros((w, 8, 28), np.int64)
        for j in range(28):
            pred = (a1 * P + a2 * N + 32) >> 6
            r = x[:, j:j + 1] - pred
            n = np.clip(((r << shifts) + 2048) >> 12, -8, 7)
            d = np.clip(((n << 12) >> shifts) + pred, -32768, 32767)
            e = x[:, j:j + 1] - d
            err += e * e
            q[:, :, j] = n
            a2, a1 = a1, d
        best = err.argmin(axis=1)
        rows = np.arange(w)
        params[:w, b] = (filt[0, best] << 4) | shifts[rows, best]
        nibs[:w, b] = q[rows, best]
        s1[:w], s2[:w] = a1[rows, best], a2[rows, best]
        in1[:w], in2[:w] = x[:, 27], x[:, 26]
    out = [None] * len(lanes)
    for k, i in enumerate(order):
        out[i] = (params[k, :nb[k]], nibs[k, :nb[k]])
    return out


_EDC_TABLE = None


def edc_many(blocks):
    """EDC of many equal-length byte strings at once (uint8[k, n] -> uint32[k])."""
    global _EDC_TABLE
    if _EDC_TABLE is None:
        edc(b'')
        _EDC_TABLE = np.array(edc.__defaults__[0], np.uint32)
    e = np.zeros(len(blocks), np.uint32)
    for i in range(blocks.shape[1]):
        e = (e >> np.uint32(8)) ^ _EDC_TABLE[(e ^ blocks[:, i]) & 0xFF]
    return e


def finish(sectors):
    """uint8[k, 2336] with subheaders and data -> list of sectors with the EDC recomputed."""
    sectors[:, 2312:2332] = 0
    e = edc_many(sectors[:, :2332])
    sectors[:, 2332:2336] = e.astype('<u4').view(np.uint8).reshape(-1, 4)
    return [bytes(s) for s in sectors]


def pack_sectors(left, right, ch, last_flag=True):
    """Encoded L/R block streams (72 blocks per sector each) -> 2336-byte audio sectors.
    Group layout as decode_sector reads it: params of units 0..7 at bytes 4..11 (copies of 0..3 at 0..3 and of
    4..7 at 12..15); sample j of unit u in byte 16 + 4j + u/2, low nibble for even (left) units."""
    lp, ln = left
    rp, rn = right
    k = len(lp) // 72
    L = (ln.astype(np.int16) & 0xF).reshape(k, 18, 4, 28).transpose(0, 1, 3, 2)
    R = (rn.astype(np.int16) & 0xF).reshape(k, 18, 4, 28).transpose(0, 1, 3, 2)
    data = (L | (R << 4)).astype(np.uint8).reshape(k, 18, 112)
    par = np.stack((lp.reshape(k, 18, 4), rp.reshape(k, 18, 4)), axis=3).reshape(k, 18, 8).astype(np.uint8)
    head = np.concatenate((par[:, :, 0:4], par, par[:, :, 4:8]), axis=2)
    body = np.concatenate((head, data), axis=2).reshape(k, PAYLOAD)
    sec = np.zeros((k, SECTOR), np.uint8)
    sec[:, 0:8] = (1, ch, 0x64, 1, 1, ch, 0x64, 1)
    if last_flag and k:
        sec[-1, 2] = sec[-1, 6] = 0xE4
    sec[:, 8:8 + PAYLOAD] = body
    return finish(sec)


def encode_streams(streams):
    """streams: list of (pcm int32[n, 2] with n a multiple of SPS, channel) -> list of sector lists."""
    lanes = []
    for pcm, _ in streams:
        lanes += [pcm[:, 0], pcm[:, 1]]
    enc = encode_lanes(lanes)
    return [pack_sectors(enc[2 * i], enc[2 * i + 1], ch) for i, (_, ch) in enumerate(streams)]


def relabel(sectors, ch):
    """Copies of existing audio sectors into another channel (channel bytes and EDC only)."""
    if not sectors:
        return []
    sec = np.frombuffer(b''.join(sectors), np.uint8).reshape(-1, SECTOR).copy()
    sec[:, 1] = sec[:, 5] = ch
    return finish(sec)


# ------------------------------------------------------------------------------------------------
# Schedule (from the retail data) and tables
def music_lists():
    import bag2endings
    read, table, _ = bag2endings.load('USA', str(ROOT / 'extracted/USA'))
    out = {}
    for c in CHARS:
        d, _ = read(c, table(0, c), 8 * 32)
        lst = []
        for i in range(0, len(d) - 7, 8):
            t, tr = struct.unpack_from('<ii', d, i)
            if t < 0:
                break
            lst.append((t, tr))
        out[c] = lst
    return out


def exe_tables():
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    return exe


def ce_tables():
    """Current CE length/volume tables (224 entries) from the newest built executable."""
    for p in (ROOT / 'BAG2_build/candidate/files/SLUS_011.59',):
        if p.exists():
            d = p.read_bytes()
            o = lambda a: 0x800 + a - 0x80010000
            return list(struct.unpack_from('<224H', d, o(LEN_TABLE))), list(d[o(VOL_TABLE):o(VOL_TABLE) + 224])
    raise FileNotFoundError('need a built candidate for the CE XA tables')


def sections(lst):
    """(backstory entries, return entry) of a music list: backstory = tracks of files E07..E23 (index >= 10)
    after the opening, return = the E03/E04 request (file 6/7)."""
    back = [(t, tr) for t, tr in lst if tr >> 3 >= 10]
    ret = [(t, tr) for t, tr in lst if tr >> 3 in (6, 7)]
    if not back or len(ret) != 1:
        raise ValueError(f'unexpected ending music list {lst}')
    times = [t for t, _ in lst]
    if sorted(times) != times:
        raise ValueError('music list is not time-ordered')
    return back, ret[0]


# ------------------------------------------------------------------------------------------------
# Mixing
def duck(narr, theme):
    """Per-sample theme gain <= 1 so that |narr + g*theme| <= LIMIT (stereo-linked, smoothed, look-ahead)."""
    n = len(narr)
    if n == 0:
        return np.ones(0)
    room = np.maximum(LIMIT - np.abs(narr).max(axis=1), 0).astype(np.float64)
    need = np.abs(theme).max(axis=1)
    r = np.where(need > room, room / np.maximum(need, 1e-9), 1.0)
    blk = 64
    nb = -(-n // blk)
    rb = np.ones(nb * blk)
    rb[:n] = r
    rb = rb.reshape(nb, blk).min(axis=1)
    rad = 12                                            # ~20 ms either side, then an 8-block average
    padded = np.concatenate((np.ones(rad), rb, np.ones(rad)))
    mins = np.min(np.stack([padded[k:k + nb] for k in range(2 * rad + 1)]), axis=0)
    ker = np.ones(9) / 9
    smooth = np.convolve(np.concatenate((np.full(4, mins[0]), mins, np.full(4, mins[-1]))), ker, 'valid')
    smooth = np.minimum(smooth, mins + 0.0)              # never above the block minimum... of its window
    x = (np.arange(n) + 0.5) / blk - 0.5
    return np.clip(np.interp(x, np.arange(nb), smooth), 0, 1)


def fade_env(t, back_start, ret_time):
    """Theme gain over wall time t (s): 1 until FADE_PRE before the cut back, linear to 0 FADE_POST after."""
    a, b = ret_time / 60 - FADE_PRE, ret_time / 60 + FADE_POST
    return np.clip((b - t) / (b - a), 0, 1)


def mix(narr, theme, gain, t0, back_start, ret_time, length):
    """narr int32[n,2]; theme decoded song; t0 = wall time (timer units) of this clip's request."""
    out = np.zeros((length, 2), np.float64)
    out[:len(narr)] = narr[:length]
    off = int(round((t0 - back_start) / 60 * RATE))
    seg = np.zeros((length, 2), np.float64)
    avail = theme[off:off + length]
    seg[:len(avail)] = avail
    t = t0 / 60 + np.arange(length) / RATE
    seg *= (gain * fade_env(t, back_start, ret_time))[:, None]
    seg *= duck(out, seg)[:, None]
    return np.clip(np.round(out + seg), -32768, 32767).astype(np.int32)


# ------------------------------------------------------------------------------------------------
def build_plan_data():
    """Everything both the build and the Studio plan need: streams to write and table entries."""
    lists = music_lists()
    lengths, vols = ce_tables()
    files = {}
    def xa(f):
        if f not in files:
            files[f] = XaFile(f)
        return files[f]
    theme_cache = {}
    def theme(track):
        if track not in theme_cache:
            theme_cache[track] = decode(xa(track >> 3).audio(track & 7)).astype(np.float64)
        return theme_cache[track]

    jobs, copies, table = [], [], {}
    for c in CHARS:
        lst = lists[c]
        back, (ret_t, ret_tr) = sections(lst)
        b0 = back[0][0]
        nexts = {t: n for (t, _), (n, _) in zip(lst, lst[1:])}
        # US theme = track c (stage c's song); JP theme of the four switchable songs = c + 16 (BUST2_03).
        for theme_track in [c] + ([c + 16] if c in SOUNDTRACK_BIT else []):
            jp = theme_track >= 16
            for t, tr in back + [(ret_t, ret_tr)]:
                ch = tr & 7
                target = tr + (JP_OFFSET[ch] if jp else 0)
                src = xa(tr >> 3).audio(ch)
                narr = decode(src)
                gain = GAIN * vols[theme_track] / vols[tr]
                if tr == ret_tr:
                    # Fade tail only: re-encode the sectors until the fade has been silent for 0.5 s.
                    need = (FADE_POST + 0.5) * RATE
                    count = min(len(src), int(math.ceil(need / SPS)))
                    pcm = mix(narr[:count * SPS], theme(theme_track), gain, t, b0, ret_t, count * SPS)
                    jobs.append(dict(char=c, track=tr, target=target, pcm=pcm, tail=src[count:], seconds=None))
                else:
                    seconds = max(len(narr) / RATE, (nexts[t] - t) / 60 + MARGIN)
                    count = int(math.ceil(seconds * RATE / SPS))
                    pcm = mix(narr, theme(theme_track), gain, t, b0, ret_t, count * SPS)
                    jobs.append(dict(char=c, track=tr, target=target, pcm=pcm, tail=[], seconds=count * SPS / RATE))
        # JP characters: tracks without a theme are copied to the JP slot unchanged.
        if c in SOUNDTRACK_BIT:
            mixed = {tr for t, tr in back} | {ret_tr}
            for t, tr in lst:
                if tr >= 32 and tr not in mixed:
                    copies.append(dict(char=c, track=tr, target=tr + JP_OFFSET[tr & 7]))
    # Capoeira's ch-2 tracks move with the Comet bit: duplicate his final streams into ch 6.
    for t, tr in lists[10]:
        if tr >= 32 and tr & 7 == 2:
            copies.append(dict(char=10, track=tr, target=tr + 4, final=True))
    return lists, lengths, vols, xa, jobs, copies


def inputs_digest():
    h = hashlib.sha256()
    h.update(Path(__file__).read_bytes())
    h.update((ROOT / 'tools/xa_split.py').read_bytes())
    for n in range(4):
        h.update(name_of(n).encode())
        h.update(hashlib.sha256((XA_DIR / name_of(n)).read_bytes()).digest())
    for n in range(4, 27):
        h.update(hashlib.sha256((XA_DIR / name_of(n)).read_bytes()).digest())
    h.update(str(GEN).encode())
    return h.hexdigest()


def generate():
    """Encode the mixes and write every touched XA file; returns the report (also written as JSON)."""
    lists, lengths, vols, xa, jobs, copies = build_plan_data()
    encoded = encode_streams([(j['pcm'], j['target'] & 7) for j in jobs])
    streams = {}                                  # target track -> sectors
    for j, secs in zip(jobs, encoded):
        if j['tail']:
            # Keep the original sectors after the fade; the last re-encoded sector is not the EOF.
            last = bytearray(secs[-1])
            last[2] = last[6] = 0x64                       # relabel() below recomputes every EDC
            secs = secs[:-1] + [bytes(last)] + list(j['tail'])
        streams[j['target']] = relabel(secs, j['target'] & 7)
    for cp in copies:
        src = streams.get(cp['track']) if cp.get('final') else None
        if src is None:
            src = xa(cp['track'] >> 3).audio(cp['track'] & 7)
        if cp['target'] in streams:
            raise ValueError(f'track {cp["target"]} is written twice')
        streams[cp['target']] = relabel(src, cp['target'] & 7)
    # Occupied channels the plan must not overwrite: every original audio channel not rewritten here.
    report = dict(schema=1, tracks={}, files={})
    by_file = {}
    for tr, secs in streams.items():
        by_file.setdefault(tr >> 3, {})[tr & 7] = secs
    for f in range(4, 27):
        base = xa(f)
        chans = by_file.get(f, {})
        for ch in chans:
            orig = [i for i in range(ch, base.count, 8) if base.data[i * SECTOR + 2] & 4 and base.data[i * SECTOR + 1] == ch]
            owner = (f << 3) | ch
            if orig and owner not in {j['track'] for j in jobs} | {j['target'] for j in jobs}:
                raise ValueError(f'{name_of(f)} ch {ch} holds audio that is not this tool\'s')
        rows = base.count // 8
        need = max([rows] + [len(s) for s in chans.values()])
        if need > rows or (need * 8 - 1 - 7) // 8 < 0:
            pass
        out = []
        eof = base.sector(base.count - 1)
        if eof[2] != 0x80:
            raise ValueError(f'{name_of(f)}: last sector is not the file EOF filler')
        blank = bytes(eof[:2]) + b'\x00' + bytes(eof[3:])
        total = need * 8
        for i in range(total):
            ch, row = i % 8, i // 8
            if ch in chans:
                secs = chans[ch]
                out.append(secs[row] if row < len(secs) else blank)
            elif i < base.count - 1:
                out.append(base.sector(i))
            else:
                out.append(blank)
        if out[-1][2] & 4:
            out += [blank] * 8
        out[-1] = eof
        data = b''.join(out)
        OUT.mkdir(parents=True, exist_ok=True)
        (OUT / name_of(f)).write_bytes(data)
        report['files'][name_of(f)] = dict(sectors=len(out), grown=len(out) - base.count,
                                           sha256=hashlib.sha256(data).hexdigest())
    for tr, secs in sorted(streams.items()):
        report['tracks'][str(tr)] = dict(sectors=len(secs), seconds=round(len(secs) * SPS / RATE, 3))
    report['inputs'] = inputs_digest()
    (OUT / 'report.json').write_text(json.dumps(report, indent=1) + '\n')
    return report


# ------------------------------------------------------------------------------------------------
# Studio plan: table entries and the Stage Play swap
def swap_code():
    """The SWAP routine (16 words) and the call-site word. NEW CE code, hand-assembled here.

    SWAP:  lui   t0, 0x8005            ; first: the caller's delay slot just loaded s0 (load delay)
           srl   t3, s0, 5             ; tracks < 32 (themes, credits): t3 = 0 -> return unchanged
           beqz  t3, ret
           lbu   t0, -0x979(t0)        ; soundtrack bits 8004F687 (relinked with the save block)
           sll   t1, s0, 2             ; sllv uses the low 5 bits: 4 * channel
           lui   t2, 0x0080
           ori   t2, t2, 0x2401        ; nibble per channel at bit 28 - 4ch: ch2 8, ch4 2, ch5 4, ch7 1
           sllv  t2, t2, t1            ; this channel's nibble -> bits 28..31
           sll   t0, t0, 28            ; soundtrack bits 0..3 -> bits 28..31
           and   t2, t2, t0
           beqz  t2, ret               ; bit clear (or a channel without a bit)
           sra   t3, t2, 31            ; t3 = 0 on the beqz path; -1 for Comet (bit 3 = sign)
           sll   t3, t3, 2             ; -4 / 0
           addiu t3, t3, 8             ; Comet +4 (ch 6 of the same file), others +8 (next file)
    ret:   jr    ra
           addu  s0, s0, t3
    """
    hi = (SOUNDTRACK_BYTE + 0x8000) >> 16
    lo = (SOUNDTRACK_BYTE - (hi << 16)) & 0xFFFF
    T0, T1, T2, T3, S0, RA = 8, 9, 10, 11, 16, 31
    def I(op, rs, rt, imm): return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)
    def R(rs, rt, rd, sh, fn): return (rs << 21) | (rt << 16) | (rd << 11) | (sh << 6) | fn
    words = [
        I(0x0F, 0, T0, hi),                 # lui t0, hi
        R(0, S0, T3, 5, 0x02),              # srl t3, s0, 5
        I(0x04, T3, 0, 12),                 # beqz t3, ret (index 14: 14 - 3 = 11? computed below)
        I(0x24, T0, T0, lo),                # lbu t0, lo(t0)
        R(0, S0, T1, 2, 0x00),              # sll t1, s0, 2
        I(0x0F, 0, T2, 0x0080),             # lui t2, 0x0080
        I(0x0D, T2, T2, 0x2401),            # ori t2, t2, 0x2401
        R(T1, T2, T2, 0, 0x04),             # sllv t2, t2, t1
        R(0, T0, T0, 28, 0x00),             # sll t0, t0, 28
        R(T2, T0, T2, 0, 0x24),             # and t2, t2, t0
        I(0x04, T2, 0, 0),                  # beqz t2, ret
        R(0, T2, T3, 31, 0x03),             # sra t3, t2, 31
        R(0, T3, T3, 2, 0x00),              # sll t3, t3, 2
        I(0x09, T3, T3, 8),                 # addiu t3, t3, 8
        R(RA, 0, 0, 0, 0x08),               # jr ra
        R(S0, T3, S0, 0, 0x21),             # addu s0, s0, t3
    ]
    ret = 14
    words[2] = I(0x04, T3, 0, ret - 3)
    words[10] = I(0x04, T2, 0, ret - 11)
    call = 0x0C000000 | (SWAP >> 2) & 0x3FFFFFF
    return words, call


def swap_reference(track, bits):
    """What SWAP returns (s0) for a track and soundtrack byte (Python model used by the tests)."""
    if track >> 5 == 0:
        return track
    nib = (0x00802401 << (4 * (track & 7)) & 0xFFFFFFFF) & ((bits << 28) & 0xFFFFFFFF)
    if nib == 0:
        return track
    return track + (4 if nib & 0x80000000 else 8)


def planned_old():
    """{(component, address): old byte} of the plan already applied (so a rerun after a build that contains
    the edits still plans against the pre-edit bytes)."""
    out = {}
    if PLAN.exists():
        for e in json.loads(PLAN.read_text()):
            a = int(e['address'], 16)
            for k, v in enumerate(bytes.fromhex(e['old'])):
                out[(e['component'], a + k)] = v
    return out


def studio_plan():
    lists, lengths, vols, xa, jobs, copies = build_plan_data()
    known = planned_old()
    tbl = bytearray(struct.pack('<224H', *lengths))
    for k in range(len(tbl)):
        tbl[k] = known.get(('Main Executable', LEN_TABLE + k), tbl[k])
    lengths = list(struct.unpack('<224H', tbl))
    vols = [known.get(('Main Executable', VOL_TABLE + k), v) for k, v in enumerate(vols)]
    new_len, new_vol = list(lengths), list(vols)
    for j in jobs:
        if j['seconds'] is not None:
            need = int(math.ceil(j['seconds'])) + 1
            new_len[j['track']] = max(new_len[j['track']], need)
    for j in jobs:
        new_len[j['target']] = new_len[j['track']]
        new_vol[j['target']] = new_vol[j['track']]
    for cp in copies:
        new_len[cp['target']] = new_len[cp['track']]
        new_vol[cp['target']] = new_vol[cp['track']]
    plan = []
    def add(component, path, addr, old, new):
        if old != new:
            plan.append(dict(component=component, project_path=path, address=f'{addr:08X}', old=old.hex(), new=new.hex()))
    MAIN = ('Main Executable', '/CE Workspace/Main Executable')
    add(*MAIN, LEN_TABLE, struct.pack('<224H', *lengths), struct.pack('<224H', *new_len))
    add(*MAIN, VOL_TABLE, bytes(vols), bytes(new_vol))
    words, call = swap_code()
    ovl = bytearray(stage_play_current())
    o = lambda a: a - 0x8008F6C0
    for a in range(SWAP, SWAP + 64):
        ovl[o(a)] = known.get(('Stage Play', a), ovl[o(a)])
    for a in range(CALL_SITE, CALL_SITE + 4):
        ovl[o(a)] = known.get(('Stage Play', a), ovl[o(a)])
    SP = ('Stage Play', '/CE Workspace/Stage Play')
    old_swap = bytes(ovl[o(SWAP):o(SWAP) + 64])
    # The dead tail of the retail hard-coded pointer code (USA 800926C8..80092707, read 2026-11-06).
    if old_swap[:4] != bytes.fromhex('1e80023c'):
        raise ValueError(f'{SWAP:08X} is not the unreachable retail tail: {old_swap.hex()}')
    add(*SP, SWAP, old_swap, struct.pack('<16I', *words))
    old_call = bytes(ovl[o(CALL_SITE):o(CALL_SITE) + 4])
    if old_call != bytes(4):
        raise ValueError(f'{CALL_SITE:08X} is not the music list\'s load-delay nop: {old_call.hex()}')
    add(*SP, CALL_SITE, old_call, struct.pack('<I', call))
    # Minimal entries: split the two big table edits into changed runs.
    out = []
    for e in plan:
        old, new = bytes.fromhex(e['old']), bytes.fromhex(e['new'])
        a, i = int(e['address'], 16), 0
        while i < len(old):
            if old[i] == new[i]:
                i += 1
                continue
            k = i
            while k < len(old) and (old[k] != new[k] or (k + 1 < len(old) and old[k + 1] != new[k + 1])):
                k += 1
            out.append(dict(e, address=f'{a + i:08X}', old=old[i:k].hex(), new=new[i:k].hex()))
            i = k
    return out


def stage_play_current():
    """Stage Play body of the built candidate (Studio base + edits; the applier re-checks every old byte
    against the live Studio program)."""
    from bag2font import children
    rows = children((ROOT / 'BAG2_build/candidate/files/BUST2.BIN').read_bytes())
    return bytes(rows[3][12:])


def check_studio(plan):
    """Planned bytes that the exported Studio state (baseline + patches/ghidra/edits.json) does not hold."""
    ws = {c['name']: c for c in json.loads(WORKSPACE.read_text())['components']}
    doc = {c['name']: c for c in json.loads(EDITS.read_text())['components']}
    images = {}
    missing = []
    for e in plan:
        name = e['component']
        if name not in images:
            data = bytearray(Path(ws[name]['baseline']).read_bytes())
            for ch in doc.get(name, {}).get('changes', []):
                n = bytes.fromhex(ch['new'])
                data[ch['offset']:ch['offset'] + len(n)] = n
            images[name] = (int(ws[name]['base'], 16), data)
        base, data = images[name]
        a, want, old = int(e['address'], 16) - base, bytes.fromhex(e['new']), bytes.fromhex(e['old'])
        # Only the bytes this plan changes: a merged entry spans neighbours it leaves alone (80048F3D..F3F covers
        # track 206's level, which Hiro (BAG1)'s song sets, 2026-11-13).
        if any(data[a + i] != want[i] for i in range(len(want)) if want[i] != old[i]):
            missing.append(f'{name} {e["address"]}')
    return missing


def write_wavs(folder):
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    _, _, _, xa, jobs, _ = build_plan_data()
    for j in jobs:
        with wave.open(str(folder / f'c{j["char"]:02d}_t{j["track"]}_to{j["target"]}.wav'), 'wb') as w:
            w.setnchannels(2); w.setsampwidth(2); w.setframerate(RATE)
            w.writeframes(np.clip(j['pcm'], -32768, 32767).astype('<i2').tobytes())


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'plan':
        plan = studio_plan()
        PLAN.parent.mkdir(parents=True, exist_ok=True)
        PLAN.write_text(json.dumps(plan, indent=1) + '\n')
        print(f'{len(plan)} Studio edits written to {PLAN}')
        return
    if len(sys.argv) > 2 and sys.argv[1] == 'wav':
        write_wavs(sys.argv[2])
        return
    plan = json.loads(PLAN.read_text())
    missing = check_studio(plan)
    if missing:
        raise ValueError(f'{len(missing)} ending-theme Studio edits are not in patches/ghidra/edits.json '
                         f'(first: {missing[0]}). Apply {PLAN} in BAG2CE_Studio and export.')
    rep = OUT / 'report.json'
    digest = inputs_digest()
    if rep.exists() and json.loads(rep.read_text()).get('inputs') == digest and all(
            (OUT / n).exists() and hashlib.sha256((OUT / n).read_bytes()).hexdigest() == v['sha256']
            for n, v in json.loads(rep.read_text())['files'].items()):
        print('ending themes: cached', OUT)
        return
    report = generate()
    print(f'ending themes: {len(report["tracks"])} tracks in {len(report["files"])} files -> {OUT}')


if __name__ == '__main__':
    main()
