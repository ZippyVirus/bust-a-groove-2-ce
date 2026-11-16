"""Construct every rest matrix after setup copies and runtime reparenting.

Rebuild descendants too. Moving only the relinked node leaves its children in
their original modeller positions. The legacy hand_place did exactly that.
"""
import numpy as np

def hand_place(nodes,world,local,parent,hands,scale):
    import bag2gltf as G
    cand={}
    for c in hands['codes'].values():
        for p,h in c['links']:
            if h is not None and p not in cand.setdefault(h,[]):cand[h].append(p)
    sources={int(k):v[0]for k,v in hands.get('copies',{}).items()}
    folded={}
    # Parent candidates of all existing runtime-swapped nodes are either
    # unique or share a forearm. Resolve the unique edges first.
    for k,ps in cand.items():
        if len(ps)==1:parent[k]=ps[0]
    for k,ps in cand.items():
        if len(ps)>1:
            tops={parent[p]for p in ps};assert len(tops)==1,(k,ps,tops)
            parent[k]=next(iter(tops));folded[k]=ps[0]
    done=set();busy=set()
    def W(k):
        if k in done:return
        assert k not in busy,('runtime parent cycle',k);busy.add(k)
        p=parent[k]
        if p>=0:W(p)
        acc=local[p][4]if p>=0 else np.ones(3)
        prefix=np.eye(4)
        if k in folded:
            hand=folded[k];hl=G.node_local(nodes[sources.get(hand,hand)]['xform'],scale,acc);prefix=hl[0];acc=hl[4]
        loc=G.node_local(nodes[sources.get(k,k)]['xform'],scale,acc);matrix=prefix@loc[0]
        local[k]=(matrix,loc[1],loc[2],loc[3],loc[4]);world[k]=(world[p]if p>=0 else np.eye(4))@matrix
        busy.remove(k);done.add(k)
    for k in range(len(nodes)):W(k)
    return parent
