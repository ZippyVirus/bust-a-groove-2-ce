"""Busy-wait loops (li at,N / bnez at,self / addiu at,at,-1) in the executable and in a trace: where, and how many
instructions a traced frame spent in them. usage: scan_delays.py <SLUS> [trace.txt ...]"""
import sys, struct, collections
exe = open(sys.argv[1], 'rb').read()
words = struct.unpack(f'<{(len(exe) - 0x800) // 4}I', exe[0x800:0x800 + (len(exe) - 0x800) // 4 * 4])
sites = [0x80010000 + 4 * i for i, w in enumerate(words[:-1]) if w == 0x1420FFFF and words[i + 1] == 0x2421FFFF]
print('executable:', len(sites), 'loops:', ' '.join(f'{a:08X}(n={words[(a - 0x80010000) // 4 - 1] & 0xFFFF})' for a in sites))
for t in sys.argv[2:]:
    c = collections.Counter(); total = 0; prev = None
    with open(t, errors='replace') as h:
        for line in h:
            if line[8:9] != ':': continue
            if line.startswith('8001ea3c') and total: break
            total += 1
            if line[10:18] == '1420ffff': c[line[:8]] += 1
    print(t.split('/')[-1], 'instructions', total, 'in delay loops (2 per pass):', 2 * sum(c.values()), f'= {200 * sum(c.values()) / total:.1f}%')
    for a, n in c.most_common(12): print('   ', a, n, 'passes')
