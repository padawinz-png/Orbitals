# Plan for 1000 stages, galaxies kept at 4 stages + finale: 200 galaxies.
# Old galaxy g becomes new galaxies 2g-1 and 2g. Its 4 stages alternate with 4 new ones
# (old, new, old, new | old, new, old, new), each new stage aiming for the midpoint of the old stages around it,
# so difficulty is spread evenly. Galaxy 2g keeps old galaxy g's finale; galaxy 2g-1 gets a new finale placeholder.
# Galaxies 108-200 have no theme yet: they show the original theme (Antique Chart) as a placeholder.
import json,math
S=json.load(open('existing-stages.json'))
reg=[x for x in S if not (x['i']%5==4)]   # 400 existing stages in play order
fin=[S[g*5+4] for g in range(100)]
mid=[]
for i,x in enumerate(reg):
    nxt=reg[i+1]['moves'] if i+1<len(reg) else round(x['moves']*1.03)
    if i==0: t=(reg[0]['moves']+reg[1]['moves'])/2*0.75   # after the tutorial: a gentle step
    else: t=(x['moves']+nxt)/2
    nb=[y for y in (x,reg[i+1] if i+1<len(reg) else None) if y]
    sz=min(nb,key=lambda y:y['moves'])
    mid.append({'new':True,'target':round(t),'lo':math.floor(t*0.94),'hi':math.ceil(t*1.06),'rings':sz['rings'],'sectors':sz['sec']})
seq=[]
for i in range(400): seq.append({'new':False,'stage':reg[i]['name'],'moves':reg[i]['moves']}); seq.append(mid[i])
plan=[];rows=[]
for G in range(200):
    st=seq[G*4:G*4+4]
    og=G//2
    f={'finale':True,'placeholder':not(G%2==1 and og<10),'stage':fin[og]['name'] if G%2==1 else None,'new':G%2==0}
    slots=st+[f]
    for k,x in enumerate(slots): x['slot']=G*5+k+1
    plan.append({'galaxy':G+1,'theme':'own' if G<107 else 'placeholder (Antique Chart)','slots':slots})
    rows.append((G+1,[(x['stage'],x['moves']) if not x['new'] else ('new',x['target']) for x in st]))
json.dump(plan,open('stage-plan-1000.json','w'),indent=1)
with open('stage-plan-1000.md','w') as fo:
    fo.write('# Stage plan: 1000 stages in 200 galaxies (plan only, nothing generated)\n\n')
    fo.write('- Galaxies stay at 4 stages + finale. 1000 slots = 200 galaxies.\n- Old galaxy g becomes galaxies 2g−1 and 2g: its 4 stages alternate with 4 new ones, so the 400 new stages are spread evenly through the whole game.\n')
    fo.write('- Each new stage aims for the midpoint of the old stage before it and the one after it (±6%), with the smaller one\'s rings and sectors.\n- Finales: galaxy 2g keeps old galaxy g\'s finale (real for I–X, placeholders after). Galaxy 2g−1 gets a new finale placeholder (100 new placeholders).\n')
    fo.write('- Themes: galaxies 1–107 keep the theme of the same number; 108–200 show the original theme (Antique Chart) as a placeholder.\n- Old stages get new numbers, so saved progress will need a one-time conversion when this is built.\n\n')
    fo.write('| Galaxy | Stages (old name or new, fewest moves) |\n|---|---|\n')
    for g,r in rows: fo.write(f'| {g} | '+', '.join(f'{a} {b}' if a=='new' else f'{a} {b}' for a,b in r)+' |\n')
print(rows[0],rows[1],rows[99],rows[199]);print(sum(1 for p in plan for s in p['slots']),sum(1 for p in plan for s in p['slots'] if s.get('new') and not s.get('finale')))
import matplotlib;matplotlib.use('Agg');import matplotlib.pyplot as plt,numpy as np
xe=[s['slot'] for p in plan for s in p['slots'] if not s.get('new') and not s.get('finale')];ye=[s['moves'] for p in plan for s in p['slots'] if not s.get('new') and not s.get('finale')]
xn=[s['slot'] for p in plan for s in p['slots'] if s.get('new') and not s.get('finale')];yn=[s['target'] for p in plan for s in p['slots'] if s.get('new') and not s.get('finale')]
fig,ax=plt.subplots(figsize=(14,5),dpi=130);fig.patch.set_facecolor('#101b33');ax.set_facecolor('#101b33')
ax.axvspan(107*5,1000,color='#ffffff',alpha=0.04);ax.text(107*5+8,8,'galaxies 108–200: placeholder theme',color='#99a',fontsize=9)
ax.scatter(xe,ye,s=6,c='#e8c37a',label='Existing stages (400)');ax.scatter(xn,yn,s=6,c='#6fb0ff',label='New stages to generate (400)')
ax.set_xlim(0,1001);ax.set_xlabel('Stage',color='#ddd');ax.set_ylabel('Fewest moves',color='#ddd');ax.tick_params(colors='#bbb')
for sp in ax.spines.values():sp.set_color('#556')
ax.set_title('Orbitals: plan for 1000 stages — 200 galaxies of 4 stages + finale placeholder',color='#e8c37a')
ax.legend(facecolor='#101b33',labelcolor='#ddd',edgecolor='#556',loc='upper left');fig.tight_layout();fig.savefig('stage-plan-1000-overview.png',facecolor=fig.get_facecolor())
