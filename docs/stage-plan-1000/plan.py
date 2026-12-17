# Plan for 1000 stages: every galaxy goes from 5 slots (4 stages + finale) to 10 (9 stages + finale).
# The 5 new stages per galaxy sit between the existing ones, each aiming for the midpoint of its neighbours'
# fewest moves, so difficulty rises smoothly. Finales stay where they are (placeholders from galaxy XI on).
import json,math
S=json.load(open('/tmp/stages.json'))
G=100
reg=[[S[g*5+j] for j in range(4)] for g in range(G)]
fin=[S[g*5+4] for g in range(G)]
plan=[];rows=[]
for g in range(G):
    m=[x['moves'] for x in reg[g]]
    prev=reg[g-1][3]['moves'] if g else m[0]
    nxt=reg[g+1][0]['moves'] if g<G-1 else round(m[3]*1.05)
    tg=[(prev+m[0])/2,(m[0]+m[1])/2,(m[1]+m[2])/2,(m[2]+m[3])/2,(m[3]+nxt)/2]
    if g==0: tg[0]=(m[0]+m[1])/2*0.75  # after the tutorial: a gentle step up to Prima
    seq=[]
    nb=[(None,reg[g][0]),(reg[g][0],reg[g][1]),(reg[g][1],reg[g][2]),(reg[g][2],reg[g][3]),(reg[g][3],None)]
    for k in range(5):
        a,b=nb[k];ref=[x for x in (a,b) if x]
        size=min(ref,key=lambda x:x['moves'])
        new={'new':True,'target':round(tg[k]),'lo':math.floor(tg[k]*0.94),'hi':math.ceil(tg[k]*1.06),'rings':size['rings'],'sectors':size['sec']}
        if k<4: seq.append(new); seq.append({'new':False,'stage':reg[g][k]['name'],'moves':m[k]})
        else: seq.append(new)
    seq.append({'new':False,'stage':fin[g]['name'],'finale':True,'placeholder':g>=10,'moves':fin[g]['moves']})
    for i,x in enumerate(seq): x['slot']=g*10+i+1
    plan.append({'galaxy':g+1,'slots':seq})
    news=[x['target'] for x in seq if x.get('new')]
    allm=[x.get('target',x.get('moves')) for x in seq[:-1]]
    rows.append((g+1,m,news,sum(allm)/len(allm)))
json.dump(plan,open('stage-plan-1000.json','w'),indent=1)
with open('stage-plan-1000.md','w') as f:
    f.write('# Stage plan: 1000 stages (plan only, nothing generated)\n\n')
    f.write('Every galaxy grows from 5 slots to 10: 9 stages and the finale (still a placeholder from galaxy XI on).\n')
    f.write('The 4 existing stages keep their order; 5 new ones go before, between and after them.\n')
    f.write('Each new stage aims for the midpoint of its two neighbours\' fewest moves (±6%), using the smaller neighbour\'s ring and sector count.\n')
    f.write('Galaxy I: Primer (tutorial) stays stage 1. Stage numbers: galaxy N holds stages 10N-9 to 10N, its finale is 10N.\n\n')
    f.write('| Galaxy | Existing stages (moves) | New stages (target moves) | Avg |\n|---|---|---|---|\n')
    for g,m,n,a in rows: f.write(f'| {g} | {", ".join(map(str,m))} | {", ".join(map(str,n))} | {a:.0f} |\n')
print(rows[0],rows[9],rows[49],rows[99])
print('new stages',sum(len(r[2]) for r in rows),'total slots',sum(len(p['slots']) for p in plan))
