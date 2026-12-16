import json,subprocess,random,os,sys
P=json.load(open('/home/claude/plan/stage-plan.json'))
import sys
out=sys.argv[3] if len(sys.argv)>3 else 'results.jsonl';done={}
if os.path.exists(out):
    for l in open(out):d=json.loads(l);done[d['stage']]=d
seen={' '.join(d['rings']) for d in done.values()}|{' '.join(json.loads(l)['rings']) for f in ('results.jsonl','results2.jsonl') for l in open(f)}
def cfgs(t,g):
    if g>=41:
        return {4:[(5,14,4,26),(5,12,5,26),(6,12,4,28)],5:[(6,12,4,26),(6,12,5,30),(6,12,4,24)],
                6:[(5,14,5,28),(6,12,5,30),(5,14,4,24)],7:[(6,12,5,30),(6,12,4,26),(6,14,4,32)],
                8:[(6,12,5,30),(6,14,4,32),(6,12,4,26)],9:[(6,14,4,32),(6,12,5,30),(6,14,5,34)]}[(g-1)//10]
    if t<=100: c=[(4,14,4,18),(5,12,4,22),(4,12,4,14)]
    elif t<=120: c=[(5,12,4,22),(5,14,4,24),(4,14,4,18)]
    else: c=[(5,14,4,24),(5,12,4,22),(5,14,4,26)]
    if g>=21 and t>115: c+= [(5,14,5,28),(5,12,5,24)]
    return c
last,stop=int(sys.argv[1]),int(sys.argv[2])
for s in P['stages']:
    n=s['stage']
    if n<last or n>stop or s['pos']==5 or n in done: continue
    t=s['targetMoves'];g=s['galaxy'];rnd=random.Random(n)
    res=None
    for attempt in range(12):
        R,S,K,W=rnd.choice(cfgs(t,g));lo,hi=(t-1,t+1) if attempt<6 else tuple(s['band'])
        try:o=subprocess.run(['./og',str(R),str(S),str(K),str(W),'-',str(lo),str(hi),str(n*100+attempt),'2500','40000000'],capture_output=True,text=True,timeout=240).stdout.split()
        except subprocess.TimeoutExpired: continue
        if not o or o[0]!='OK':continue
        mv,mp=int(o[1]),int(o[2]);rings=o[3:3+R];sol=o[3+R]
        if ' '.join(rings) in seen or sol=='ERR' or len(sol)!=mv or mp<0:continue
        res=dict(stage=n,galaxy=g,pos=s['pos'],target=t,moves=mv,minPush=mp,rings=rings,sol=sol,cfg=[R,S,K,W]);break
    if res:
        seen.add(' '.join(rings));open(out,'a').write(json.dumps(res)+'\n');print(n,t,mv,mp,R,S,K,W,flush=True)
    else: print(n,'FAILED',flush=True)
