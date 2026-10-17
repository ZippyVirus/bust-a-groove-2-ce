"""frida_tree.py: print the node-link tree (header records {a, sibling, child, next root}) of a model block
(DFS child 0, BAG1 or BAG2) with matrix-slot numbers (roots 1+2 in load order: node, sibling subtree, child)."""
import sys, struct
p = sys.argv[1]; b = open(p, 'rb').read()
o, s = struct.unpack_from('<II', b, 8); m = b[o:o + s]
n = struct.unpack_from('<i', m, 0)[0]
N = [struct.unpack_from('<4i', m, 4 + 16 * i) for i in range(n)]
roots = []; r = 0
while r >= 0: roots.append(r); r = N[r][3]
order = []
def load(i):
    while i >= 0:
        order.append(i); load(N[i][1]); i = N[i][2]
for r in roots[:2]: load(r)
slot = {nd: k for k, nd in enumerate(order)}
print(n, 'nodes, roots', roots, '; slot order', order)
def walk(i, d):
    while i >= 0:
        print('  ' * d + 'node %2d  slot %s  a=%d' % (i, slot.get(i, '-'), N[i][0])); walk(N[i][2], d + 1); i = N[i][1]
for r in roots:
    print('-- root', r); print('  node %2d slot %s' % (r, slot.get(r, '-'))); walk(N[r][2], 2)
