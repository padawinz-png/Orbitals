import json,math
cur=json.load(open('dif.json'))  # [R,S,moons,moves,minPush,spin,theme] for the 50 current stages
SHAPE=[0.81,0.90,0.99,1.09,1.21]   # stage 1..5 of a galaxy, measured from galaxies II-X
CAP=150; END=146                   # G100 lands at 146: 4 moves of buffer under the 150 ceiling
def avg(g):
    if g<=10: return sum(x[3] for x in cur[(g-1)*5:g*5])/5
    return 108+(END-108)*math.log10(g/10)
ERAS=[ # (first,last,name,rings,sectors,moons,walls,focus)
 (1,1,'Kept as is','2-4','8-12','1-3','light','Tutorial galaxy, unchanged'),
 (2,10,'Foundations','3-5','8-14','2-4','light-med','Current curve; spinning-ring finale from II'),
 (11,20,'Wider orbits','4-5','12-14','4','medium','Longer walks between pushes'),
 (21,30,'Crowded skies','5','12-14','4-5','medium','Moons block each other; order matters'),
 (31,40,'Long carries','5','14-16','4-5','light','Moons carried far around a ring'),
 (41,50,'Tight lanes','5-6','12-14','5','heavy','Narrow gaps, few safe pushes'),
 (51,60,'Deep rings','6','12-16','5','medium','Inward/outward chains across 6 rings'),
 (61,70,'Tangled orbits','5-6','14-16','5','medium-heavy','Targets split across inner and outer rings'),
 (71,80,'Clockwork','6','14-16','5','medium','Timing around the spinning ring'),
 (81,90,'Gauntlet','6','14-16','5-6','heavy','Mixed tricks from earlier eras'),
 (91,100,'Grand finale','6','16','5-6','medium-heavy','Hardest boards, plateau near 146'),
]
def era(g): return next(e for e in ERAS if e[0]<=g<=e[1])
stages=[];gals=[]
for g in range(1,101):
    a=avg(g);e=era(g);row=[]
    for k in range(5):
        n=(g-1)*5+k+1
        if g<=10:
            c=cur[n-1];t=c[3];p=c[4]
        else:
            t=round(a*SHAPE[k]);p=round(t*(0.15 if k==4 else 0.38))
        lo,hi=(t,t) if g==1 else (round(t*0.94),round(t*1.06))
        s={'stage':n,'galaxy':g,'pos':k+1,'targetMoves':t,'band':[lo,hi],'targetPushes':p,
           'spinFinale':k==4 and g>=2,'spinRings':(2 if (k==4 and g>=20 and g%10==0) else 1 if (k==4 and g>=2) else 0),
           'rings':e[3],'sectors':e[4],'moons':e[5],'walls':e[6],'era':e[2],'keep':g==1,'existing':g<=10}
        stages.append(s);row.append(t)
    m=sum(row)/5
    gals.append({'galaxy':g,'era':e[2],'avgTarget':round(m,1),'avgWindow':[round(m-4,1),round(min(m+4,CAP),1)]})
json.dump({'reading':'Difficulty = fewest moves possible (the shortest solution), averaged over a galaxy\'s 5 stages.',
  'cap':CAP,'g100Target':END,'withinGalaxyShape':SHAPE,'eras':[dict(zip(['first','last','name','rings','sectors','moons','walls','focus'],e)) for e in ERAS],
  'galaxies':gals,'stages':stages},open('stage-plan.json','w'),indent=1)
print([ (x['galaxy'],x['avgTarget']) for x in gals if x['galaxy'] in (1,5,10,11,20,30,50,75,100)], max(s['targetMoves'] for s in stages))
