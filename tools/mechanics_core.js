// ---- playtest mechanics (test galaxy): wormholes, twin moons, locked lanes, heavy moons.
// Cells are numbered (ring-1)*S+sector. M describes one stage; a state is the comet cell p, the moon
// cells ms and their kinds ks (0 plain, 1 twin, 2 heavy; ks stays fixed, ms may be reordered within a kind).
function mechOf(L){
  const R=L.rings.length,S=L.rings[0].length,id=(r,s)=>(r-1)*S+s,wall=[],target=[],ms=[],ks=[];let p=-1;
  for(let r=1;r<=R;r++)for(let s=0;s<S;s++){const ch=L.rings[r-1][s],c=id(r,s);
    wall[c]=ch=='#';target[c]='o*+'.includes(ch);if(ch=='@'||ch=='+')p=c;
    if('$*TH'.includes(ch)){ms.push(c);ks.push(ch=='T'?1:ch=='H'?2:0)}}
  return {R,S,wall,target,p0:p,ms0:ms,ks,
    worm:L.worm?L.worm.map(([r,s])=>id(r,s)):null,
    lanes:L.lanes?new Set(L.lanes.map(([r,s])=>id(r,s))):null, key:L.key?id(L.key[0],L.key[1]):-1};
}
// the lanes stay shut until a moon sits on the key target
const mechLocked=(M,ms)=>!!M.lanes&&!ms.includes(M.key);
function mechNb(M,c,d,locked){const S=M.S,r=Math.floor(c/S)+1,s=c%S;
  const a=d==2?r+1:d==3?r-1:r,b=d==0?(s+1)%S:d==1?(s+S-1)%S:s;if(a<1||a>M.R)return -1;
  const n=(a-1)*S+b;if(M.wall[n])return -1;
  if(locked&&d>=2&&M.lanes.has(d==2?c:n))return -1;return n}
const mechWarp=(M,t)=>!M.worm||t<0?t:t==M.worm[0]?M.worm[1]:t==M.worm[1]?M.worm[0]:t;
// one move: returns {p,ms,hit,to,warp,twin,twinTo} or null when the move is blocked
function mechStep(M,p,ms,ks,d){
  const locked=mechLocked(M,ms),n=mechNb(M,p,d,locked);if(n<0)return null;
  const h=ms.indexOf(n);if(h<0)return {p:n,ms,hit:-1};
  if(ks[h]==2&&d>=2)return null;               // heavy moons only roll along their own ring
  const t0=mechNb(M,n,d,locked);if(t0<0||ms.includes(t0))return null;   // a moon already on the wormhole blocks the way in
  const t=mechWarp(M,t0);if(t==n||ms.includes(t))return null;
  const m2=ms.slice();m2[h]=t;let twin=-1,twinTo=-1,twinWarp=false;
  if(ks[h]==1)for(let j=0;j<ms.length;j++)if(j!=h&&ks[j]==1){ // its twin moves the same way if it can
    const u0=mechNb(M,ms[j],d,locked),u=mechWarp(M,u0);if(u>=0&&u!=n&&!m2.includes(u)&&!m2.includes(u0)){m2[j]=u;twin=j;twinTo=u;twinWarp=u!=u0}}
  return {p:n,ms:m2,hit:h,to:t,warp:t!=t0,twin,twinTo,twinWarp};
}
const mechWon=(M,ms)=>ms.every(c=>M.target[c]);
function mechKey(M,p,ms){let parts=[p];for(let k=0;k<3;k++){const g=[];for(let i=0;i<ms.length;i++)if(M.ks[i]==k)g.push(ms[i]);g.sort((a,b)=>a-b);parts.push(g.join(','))}return parts.join('|')}
// breadth-first search for the shortest solution; null = unsolvable, undefined = too big
function mechSolve(M,p,ms,limit){
  if(mechWon(M,ms))return [];
  const seen=new Map([[mechKey(M,p,ms),-1]]),Q=[[p,ms]],par=[-1],dir=[-1];
  for(let h=0;h<Q.length;h++){const [cp,cm]=Q[h];
    for(let d=0;d<4;d++){const st=mechStep(M,cp,cm,M.ks,d);if(!st)continue;const k=mechKey(M,st.p,st.ms);if(seen.has(k))continue;
      seen.set(k,Q.length);Q.push([st.p,st.ms]);par.push(h);dir.push(d);
      if(mechWon(M,st.ms)){const path=[];let c=Q.length-1;while(par[c]>=0){path.push(dir[c]);c=par[c]}return path.reverse()}
      if(Q.length>limit)return undefined}}
  return null;
}
if(typeof module!='undefined')module.exports={mechOf,mechStep,mechSolve,mechWon,mechLocked,mechNb,mechWarp};
