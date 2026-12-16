import json,matplotlib
matplotlib.use('Agg');import matplotlib.pyplot as plt
P=json.load(open('stage-plan.json'));S=P['stages'];G=P['galaxies'];E=P['eras']
bg='#0f1a30';gold='#d8b46a';cream='#efe3c4';dim='#6b7590'
plt.rcParams.update({'font.family':'DejaVu Serif','text.color':cream,'axes.labelcolor':cream,'xtick.color':cream,'ytick.color':cream})
fig=plt.figure(figsize=(16,11.5),facecolor=bg)
fig.text(0.04,0.955,'Orbitals — stage plan, stages 1–500 (galaxies I–C)',fontsize=24,color=gold)
fig.text(0.04,0.925,'Difficulty = fewest moves possible (shortest solution). Galaxy I kept as is. Galaxy C averages 146, leaving 4 moves of buffer under the 150 ceiling.',fontsize=12.5,color=cream)
ax=fig.add_axes([0.06,0.40,0.91,0.49],facecolor=bg)
cols=['#5b8fd9','#6fc3b0','#d8b46a','#e08a5a','#d95b7a']
for i,e in enumerate(E):
    x0=(e['first']-1)*5+0.5;x1=e['last']*5+0.5
    if i%2: ax.axvspan(x0,x1,color='#ffffff',alpha=0.035,lw=0)
    ax.text((x0+x1)/2,186,e['name'],ha='center',va='top',fontsize=8.5 if e['last']-e['first']<3 else 10,color=gold,rotation=90 if e['last']-e['first']<3 else 0)
for k in range(5):
    xs=[s['stage'] for s in S if s['pos']==k+1];ys=[s['targetMoves'] for s in S if s['pos']==k+1]
    ax.scatter(xs,ys,s=9,color=cols[k],label=('Stage %d'%(k+1))+(' (spinning-ring finale)' if k==4 else ''),zorder=3)
lo=[s['band'][0] for s in S];hi=[s['band'][1] for s in S];x=[s['stage'] for s in S]
ax.fill_between(x,lo,hi,color=gold,alpha=0.10,lw=0,label='Accept window per stage (±6%)')
gx=[g['galaxy']*5-2 for g in G];gy=[g['avgTarget'] for g in G]
ax.plot(gx,gy,color=cream,lw=2.2,label='Galaxy average',zorder=4)
ax.axhline(150,color='#d95b5b',ls='--',lw=1.2);ax.text(497,151.5,'ceiling 150',ha='right',color='#d95b5b',fontsize=10)
for g in (1,10,20,50,100):
    v=G[g-1]['avgTarget'];ax.annotate('%s: %.0f'%(['I','X','XX','L','C'][[1,10,20,50,100].index(g)],v),(g*5-2,v),xytext=((14,-4) if g==1 else (-26,6) if g==10 else (0,-22)),textcoords='offset points',ha='center',color=cream,fontsize=10,arrowprops=dict(arrowstyle='-',color=dim))
ax.set_xlim(0,501);ax.set_ylim(0,190);ax.set_xlabel('Stage');ax.set_ylabel('Fewest moves')
for sp in ax.spines.values(): sp.set_color(dim)
ax.legend(loc='lower right',facecolor=bg,edgecolor=dim,labelcolor=cream,fontsize=10,ncol=2)
# table
ax2=fig.add_axes([0.04,0.02,0.92,0.33]);ax2.axis('off')
hdr=['Galaxies','Era','Avg moves','Rings','Sectors','Moons','Walls','Focus']
rows=[]
for e in E:
    a=[g['avgTarget'] for g in G if e['first']<=g['galaxy']<=e['last']]
    rng=('%d'%e['first'] if e['first']==e['last'] else '%d–%d'%(e['first'],e['last']))
    rows.append([rng,e['name'],'%.0f'%a[0] if len(a)==1 else '%.0f → %.0f'%(a[0],a[-1]),e['rings'],e['sectors'],e['moons'],e['walls'],e['focus']])
t=ax2.table(cellText=rows,colLabels=hdr,loc='upper left',cellLoc='left',colWidths=[0.07,0.11,0.09,0.06,0.07,0.06,0.08,0.46])
t.auto_set_font_size(False);t.set_fontsize(10.5);t.scale(1,1.55)
for (r,c),cell in t.get_celld().items():
    cell.set_edgecolor(dim);cell.set_facecolor('#16233f' if r else '#24345a');cell.get_text().set_color(gold if r==0 else cream)
fig.text(0.04,0.005,'Every galaxy: 5 stages rising ~0.81× → 1.21× of its average. Stage 5 is a spinning-ring finale (2 spinning rings on galaxies XX, XXX … C). Pushes ≈ 38% of moves, finale ≈ 15%.',fontsize=10.5,color=dim)
fig.savefig('stage-plan-overview.png',dpi=110,facecolor=bg)
