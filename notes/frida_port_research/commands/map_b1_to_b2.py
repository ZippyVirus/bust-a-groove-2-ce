"""Propose BAG1 Frida -> BAG2 command-id mapping (uses frida_bag1_commands.json + heat_bag2_commands.json).
Writes frida_bag2_mapping_proposal.json with BAG2 raw u16 lists (stored last-input-first, 0-terminated)."""
import json
F=json.load(open('frida_bag1_commands.json',encoding='utf-8'))
H=json.load(open('heat_bag2_commands.json',encoding='utf-8'))
sh={int(k):v for k,v in F['normal_sections_shared_by_all_characters']['moves_table_80056708'].items()}
so={m['result_id']:m for m in F['solo_sections_character_specific']['moves']}
heat=H['cfg']['0']['cmds']
B2={'U':0x1000,'R':0x2000,'D':0x4000,'L':0x8000,'Tri':0x10,'O':0x20,'X':0x40,'Sq':0x80}
def raw(ascii_): return ' '.join('%04X'%B2[t] for t in ascii_.split()[::-1])+' 0000'
# level of each BAG2 id 1-42 (chain groups from 0x8004ED8C starts + branch table)
lvl={}
for L,(a,b) in enumerate([(1,4),(5,10),(11,16),(17,22),(23,30),(31,36),(37,40),(41,42)]):
    for i in range(a,b+1): lvl[i]=L
out={}
# ids 1-42: all 35 shared BAG1 moves + 7 of Frida's solo moves (the 4-input ones), sorted by length then BAG1 row,
# assigned to BAG2 ids sorted by (Heat cfg0 length, level, id) so difficulty stays monotonic.
pool=[('shared',k,sh[k]) for k in sh]+[('solo',k,so[k]) for k in (50,51,52,53,62,63,61)]
pool.sort(key=lambda c:(c[2]['len'], c[2].get('step_row',6), -c[2].get('difficulty_col',0)))
ids=sorted(range(1,43), key=lambda i:(heat[str(i)]['len'], lvl[i], i))
for i,c in zip(ids,pool):
    out[i]={'src':'%s %d'%c[:2],'ascii':c[2]['ascii'],'seq':c[2]['seq'],'len':c[2]['len'],'heat_len':heat[str(i)]['len'],'bag2_level_group':lvl[i],'bag2_raw':raw(c[2]['ascii'])}
out=dict(sorted(out.items()))
# ids 50-80: type-3 groups from Frida's solo chains (+ BAG1 finishers for the 4th quad)
plan={50:('solo',50),51:('solo',60),52:('solo',70),
      53:('solo',52),54:('solo',53),55:('solo',50),56:('solo',51),57:('solo',62),58:('solo',63),
      59:('solo',60),60:('solo',61),61:('solo',72),62:('solo',73),63:('solo',70),64:('solo',71),
      65:('solo',50),66:('solo',51),67:('solo',52),68:('solo',53),69:('solo',60),70:('solo',61),71:('solo',62),72:('solo',63),
      73:('solo',70),74:('solo',71),75:('solo',72),76:('solo',73),77:('shared',35),78:('shared',33),79:('shared',32),80:('shared',34)}
for i,(k,n) in plan.items():
    m=so[n] if k=='solo' else sh[n]
    out[i]={'src':'%s %d'%(k,n),'ascii':m['ascii'],'seq':m['seq'],'len':m['len'],'heat_len':heat[str(i)]['len'],'bag2_raw':raw(m['ascii'])}
json.dump({'note':'cfg0 proposal. cfg2 (directions only) = drop final button; cfg1 = same dirs with Heat cfg1 final button per id (Tri/Sq allowed in BAG2 cfg1 only).',
           'cfg0':out},open('frida_bag2_mapping_proposal.json','w',encoding='utf-8'),ensure_ascii=False,indent=1)
for i,v in out.items(): print(i,v['src'],v['ascii'],'(heat len %d)'%v['heat_len'])
