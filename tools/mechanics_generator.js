const C=require('./mechanics_core.js');
const mode=process.argv[2], tries=+process.argv[3]||3000, seed0=+process.argv[4]||1;
let seed=seed0;const rnd=()=>{seed=(seed*16807)%2147483647;return (seed-1)/2147483646};
const ri=n=>Math.floor(rnd()*n);
function make(){
  const R=mode=='lanes'?3+ri(2):3+ri(2),S=8,cells=[];
  const g=Array.from({length:R},()=>Array(S).fill('.'));
  for(let r=0;r<R;r++)for(let s=0;s<S;s++)cells.push([r,s]);
  const take=()=>{for(;;){const [r,s]=cells[ri(cells.length)];if(g[r][s]=='.')return [r,s]}};
  const nw=2+ri(5);for(let i=0;i<nw;i++){const [r,s]=take();g[r][s]='#'}
  const nm=2+ri(2);
  const kinds=[];for(let i=0;i<nm;i++)kinds.push(mode=='twins'&&i<2?'T':mode=='heavy'&&i==0?'H':'$');
  if(mode=='heavy'&&nm==3&&rnd()<0.4)kinds[1]='H';
  const tg=[];for(let i=0;i<nm;i++){const [r,s]=take();g[r][s]='o';tg.push([r,s])}
  const mpos=[];for(const k of kinds){let r,s;
    if(k=='H'){ // heavy moons must start on a ring that holds a target
      const tr=tg[ri(tg.length)][0];let c=0;do{s=ri(S);c++}while(g[tr][s]!='.'&&c<50);if(g[tr][s]!='.')return null;r=tr}
    else [r,s]=take();
    // avoid moons starting at a dead spot: crude check, real check is the solver
    g[r][s]=k;mpos.push([r,s])}
  // heavy: each heavy moon needs a target on its ring; reorder targets is free (any moon any target)
  if(mode=='heavy'){for(const [r] of mpos.filter((_,i)=>kinds[i]=='H'))if(!tg.some(t=>t[0]==r))return null;
    const hr=mpos.filter((_,i)=>kinds[i]=='H').map(x=>x[0]);const cnt={};hr.forEach(r=>cnt[r]=(cnt[r]||0)+1);
    for(const r in cnt)if(tg.filter(t=>t[0]==r).length<cnt[r])return null}
  const [pr,ps]=take();g[pr][ps]='@';
  const L={rings:g.map(a=>a.join(''))};
  if(mode=='worm'){const a=take();g[a[0]][a[1]]='.';const b=take();if(a[0]==b[0])return null;L.worm=[[a[0]+1,a[1]],[b[0]+1,b[1]]];
    // a wormhole spot must be empty floor
    g[a[0]][a[1]]='w';g[b[0]][b[1]]='w';L.rings=g.map(x=>x.join('').replace(/w/g,'.'))}
  if(mode=='lanes'){const key=tg[ri(tg.length)];L.key=[key[0]+1,key[1]];
    const b=1+ri(R-1);const lanes=[];for(let s=0;s<S;s++)if(g[b-1][s]!='#'&&g[b][s]!='#')lanes.push([b,s]);if(lanes.length<2)return null;L.lanes=lanes}
  return L;
}
let best=[];
for(let t=0;t<tries;t++){const L=make();if(!L)continue;const M=C.mechOf(L);
  const sol=C.mechSolve(M,M.p0,M.ms0,400000);if(!sol||sol.length<16||sol.length>34)continue;
  // the mechanic has to matter
  let ok=true,uses=0,p=M.p0,ms=M.ms0;
  for(const d of sol){const st=C.mechStep(M,p,ms,M.ks,d);
    if(mode=='worm'&&st.warp)uses++;if(mode=='twins'&&st.twin>=0)uses++;if(mode=='heavy'&&st.hit>=0&&M.ks[st.hit]==2)uses++;
    if(mode=='lanes'&&C.mechLocked(M,ms))uses+=0;p=st.p;ms=st.ms}
  if(mode=='lanes'){const M2=Object.assign({},M,{key:-99});ok=C.mechSolve(M2,M.p0,M.ms0,400000)===null;
    const M3=Object.assign({},M,{lanes:null});const s3=C.mechSolve(M3,M.p0,M.ms0,400000);ok=ok&&s3&&s3.length<sol.length;uses=1}
  if(mode=='worm'){const M2=Object.assign({},M,{worm:null});const s2=C.mechSolve(M2,M.p0,M.ms0,400000);ok=s2===null||(s2&&s2.length>sol.length+4)}
  if(mode=='twins'){const M2=Object.assign({},M,{ks:M.ks.map(()=>0)});const s2=C.mechSolve(M2,M.p0,M.ms0,400000);ok=!s2||s2.length!=sol.length}
  if(mode=='heavy'){const M2=Object.assign({},M,{ks:M.ks.map(()=>0)});const s2=C.mechSolve(M2,M.p0,M.ms0,400000);ok=s2&&s2.length<sol.length-3}
  if(!ok||!uses)continue;
  best.push({len:sol.length,uses,L,sol:sol.join('')});best.sort((a,b)=>b.uses-a.uses||b.len-a.len);best=best.slice(0,5)}
for(const b of best)console.log(b.len,b.uses,JSON.stringify(b.L),b.sol);
