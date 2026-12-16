import random, sys
from collections import deque
def neighbors(R,S,r,s):
    # dirs: 0 cw(+s),1 ccw(-s),2 out(+r),3 in(-r)
    return [(r,(s+1)%S),(r,(s-1)%S),(r+1,s),(r-1,s)]
def step(R,S,r,s,d):
    if d==0: return (r,(s+1)%S)
    if d==1: return (r,(s-1)%S)
    if d==2: return (r+1,s)
    return (r-1,s)
def solve(R,S,walls,moons,targets,player,limit=400000):
    start=(player,frozenset(moons)); T=frozenset(targets)
    q=deque([start]); prev={start:None}
    while q:
        st=q.popleft(); p,m=st
        if m==T:
            path=[];
            while prev[st]: st,d=prev[st]; path.append(d)
            return path[::-1], len(prev)
        for d in range(4):
            n=step(R,S,*p,d)
            if not(1<=n[0]<=R) or n in walls: continue
            if n in m:
                n2=step(R,S,*n,d)
                if not(1<=n2[0]<=R) or n2 in walls or n2 in m: continue
                nm=(m-{n})|{n2}
            else: nm=m
            ns=(n,nm)
            if ns not in prev:
                prev[ns]=(st,d); q.append(ns)
                if len(prev)>limit: return None,len(prev)
    return None,len(prev)
def gen(R,S,nm,nw,tries,seed):
    rnd=random.Random(seed); best=None
    cells=[(r,s) for r in range(1,R+1) for s in range(S)]
    for t in range(tries):
        c=cells[:]; rnd.shuffle(c)
        walls=set(c[:nw]); moons=c[nw:nw+nm]; targets=c[nw+nm:nw+2*nm]; player=c[nw+2*nm]
        path,n=solve(R,S,walls,moons,targets,player)
        if path is None: continue
        pushes=sum(1 for _ in path)
        score=len(path)
        if best is None or score>best[0]: best=(score,walls,moons,targets,player,path)
    return best
def fmt(R,S,b):
    score,walls,moons,targets,player,path=b
    rows=[]
    for r in range(1,R+1):
        row=''
        for s in range(S):
            x=(r,s)
            ch='.'
            if x in walls: ch='#'
            elif x in moons and x in targets: ch='*'
            elif x in moons: ch='$'
            elif x in targets: ch='o'
            elif x==player: ch='@'
            row+=ch
        rows.append(row)
    return rows
if __name__=='__main__':
    R,S,nm,nw,tries,seed=map(int,sys.argv[1:])
    b=gen(R,S,nm,nw,tries,seed)
    print(b[0], fmt(R,S,b), ''.join('cwoi'[d] for d in b[5]))
