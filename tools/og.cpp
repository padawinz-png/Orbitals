// Orbitals stage generator (hill climb). Exact: reverse BFS from every solved state gives the
// farthest start (fewest moves to solve). Optional spinning rings (no walls on them), K<=5 moons.
// usage: og R S K NW spin lo hi seed iters LIM [restart]
//   spin: "-" or "r:d[,r:d]" with r 0-based ring, d=1 (clockwise, s+1) or -1
// prints: OK moves pushesMin rings... sol
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long u64;
int R,S,K,N,NW;vector<int> nb;mt19937_64 rng;vector<int> sdir; bool SP=false;int PH=1;
inline int rot(int c){int d=sdir[c/S];return d?(c/S)*S+(c%S+d+S)%S:c;}
inline int unrot(int c){int d=sdir[c/S];return d?(c/S)*S+(c%S-d+S)%S:c;}
typedef array<int,5> M;
inline u64 enc(int p,M m,int ph){sort(m.begin(),m.begin()+K);u64 k=p;for(int i=0;i<K;i++)k|=(u64)m[i]<<(7*(i+1));return k|((u64)ph<<(7*(K+1)));}
inline void dec(u64 k,int&p,M&m,int&ph){p=k&127;for(int i=0;i<K;i++)m[i]=(k>>(7*(i+1)))&127;ph=(k>>(7*(K+1)))&15;}
struct Tab{vector<u64> key;vector<uint16_t> val;size_t mask=0,cnt=0;
  void init(size_t lg){key.assign((size_t)1<<lg,0);val.assign((size_t)1<<lg,0);mask=((size_t)1<<lg)-1;cnt=0;}
  static inline size_t h(u64 x){x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
  void grow(){vector<u64> k2;vector<uint16_t> v2;k2.swap(key);v2.swap(val);size_t lg=0;while(((size_t)1<<lg)<k2.size()*2)lg++;init(lg);
    for(size_t i=0;i<k2.size();i++)if(k2[i])ins(k2[i]-1,v2[i]);}
  // returns true if inserted (was absent)
  bool ins(u64 k,uint16_t v){if(cnt*2>mask)grow();u64 kk=k+1;size_t i=h(kk)&mask;while(key[i]){if(key[i]==kk)return false;i=(i+1)&mask;}key[i]=kk;val[i]=v;cnt++;return true;}
  int get(u64 k){u64 kk=k+1;size_t i=h(kk)&mask;while(key[i]){if(key[i]==kk)return val[i];i=(i+1)&mask;}return -1;}
};
Tab D;size_t LIM;
void build(const vector<char>&wall){nb.assign(N*4,-1);for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S,r*S+(s+S-1)%S,r+1<R?(r+1)*S+s:-1,r-1>=0?(r-1)*S+s:-1};for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}}
struct Res{int bd=-1;u64 best=0;};
Res eval(const vector<char>&wall,const vector<int>&tg){Res res;build(wall);D.init(20);vector<u64> cur,nxt;
  M g;for(int i=0;i<K;i++)g[i]=tg[i];
  for(int ph=0;ph<PH;ph++){vector<char> isT(N,0);for(int i=0;i<K;i++)isT[g[i]]=1;for(int p=0;p<N;p++)if(!wall[p]&&!isT[p]){u64 k=enc(p,g,ph);if(D.ins(k,0))cur.push_back(k);}for(int i=0;i<K;i++)g[i]=rot(g[i]);}
  vector<char> isT0(N,0);for(int i=0;i<K;i++)isT0[tg[i]]=1;
  int dd=0;
  while(!cur.empty()){
    for(u64 k:cur){int p,ph;M m;dec(k,p,m,ph);
      if(ph==0){bool onT=false;for(int i=0;i<K;i++)if(isT0[m[i]])onT=true;if(!onT&&dd>res.bd){res.bd=dd;res.best=k;}}
      int p2=SP?unrot(p):p;M m2=m;if(SP)for(int i=0;i<K;i++)m2[i]=unrot(m[i]);int pph=SP?(ph+PH-1)%PH:0;
      for(int d=0;d<4;d++){int q0=nb[p2*4+(d^1)];if(q0<0)continue;bool bl=false;int mi=-1;int f=nb[p2*4+d];
        for(int i=0;i<K;i++){if(m2[i]==q0)bl=true;if(m2[i]==f)mi=i;}if(bl)continue;
        u64 nk=enc(q0,m2,pph);if(D.ins(nk,dd+1))nxt.push_back(nk);
        if(f>=0&&mi>=0){M m3=m2;m3[mi]=p2;u64 nk2=enc(q0,m3,pph);if(D.ins(nk2,dd+1))nxt.push_back(nk2);}}
      if(D.cnt>LIM)return Res();}
    cur.swap(nxt);nxt.clear();dd++;}
  return res;}
// forward step: returns false if blocked
bool fwd(int p,M m,int ph,int d,int&p2,M&m2,int&ph2,bool&push){int n=nb[p*4+d];if(n<0)return false;m2=m;push=false;
  for(int i=0;i<K;i++)if(m[i]==n){int n2=nb[n*4+d];if(n2<0)return false;for(int j=0;j<K;j++)if(m[j]==n2)return false;m2[i]=n2;push=true;}
  p2=n;ph2=ph;if(SP){p2=rot(p2);for(int i=0;i<K;i++)m2[i]=rot(m2[i]);ph2=(ph+1)%PH;}return true;}
string solution(u64 start){string s;int p,ph;M m;dec(start,p,m,ph);int L=D.get(start);
  while(L>0){bool ok=false;for(int d=0;d<4&&!ok;d++){int p2,ph2;M m2;bool pu;if(!fwd(p,m,ph,d,p2,m2,ph2,pu))continue;if(D.get(enc(p2,m2,ph2))==L-1){s+=char('0'+d);p=p2;m=m2;ph=ph2;L--;ok=true;}}if(!ok)return "ERR";}
  return s;}
bool won(const M&m,int ph,const vector<int>&tg){ // targets rotated ph times
  for(int i=0;i<K;i++){int t=tg[i];for(int j=0;j<ph;j++)t=rot(t);bool f=false;for(int q=0;q<K;q++)if(m[q]==t)f=true;if(!f)return false;}return true;}
int minPush(u64 start,const vector<int>&tg){Tab V;V.init(20);deque<pair<u64,int>> q;q.push_back({start,0});
  unordered_map<u64,int> best;best[start]=0;
  while(!q.empty()){auto [k,c]=q.front();q.pop_front();auto it=best.find(k);if(it!=best.end()&&it->second<c)continue;if(!V.ins(k,0))continue;
    int p,ph;M m;dec(k,p,m,ph);if(won(m,ph,tg))return c;
    for(int d=0;d<4;d++){int p2,ph2;M m2;bool pu;if(!fwd(p,m,ph,d,p2,m2,ph2,pu))continue;u64 nk=enc(p2,m2,ph2);int nc=c+(pu?1:0);
      auto b=best.find(nk);if(b!=best.end()&&b->second<=nc)continue;best[nk]=nc;if(pu)q.push_back({nk,nc});else q.push_front({nk,nc});}
    if(best.size()>60000000)return -1;}
  return -1;}
string draw(u64 k,const vector<char>&wall,const vector<int>&tg){int p,ph;M m;dec(k,p,m,ph);vector<char> isT(N,0);for(int i=0;i<K;i++)isT[tg[i]]=1;string out;
  for(int r=0;r<R;r++){string row;for(int s=0;s<S;s++){int c=r*S+s;char ch='.';bool mm=false;for(int i=0;i<K;i++)if(m[i]==c)mm=true;
    if(wall[c])ch='#';else if(mm&&isT[c])ch='*';else if(mm)ch='$';else if(isT[c])ch=(c==p?'+':'o');else if(c==p)ch='@';row+=ch;}out+=(r?" ":"")+row;}return out;}
long evals=0;
int main(int argc,char**argv){R=atoi(argv[1]);S=atoi(argv[2]);K=atoi(argv[3]);NW=atoi(argv[4]);string sp=argv[5];int lo=atoi(argv[6]),hi=atoi(argv[7]);
  rng.seed(atoll(argv[8]));int iters=atoi(argv[9]);LIM=atoll(argv[10]);int restart=argc>11?atoi(argv[11]):400;N=R*S;sdir.assign(R,0);
  if(sp!="-"){SP=true;PH=S;stringstream ss(sp);string t;while(getline(ss,t,',')){int r=stoi(t.substr(0,t.find(':')));int d=stoi(t.substr(t.find(':')+1));sdir[r]=d;}}
  auto fresh=[&](vector<char>&wall,vector<int>&tg){wall.assign(N,0);tg.clear();vector<int> cs;for(int c=0;c<N;c++)if(!sdir[c/S])cs.push_back(c);shuffle(cs.begin(),cs.end(),rng);
    for(int i=0;i<NW&&i<(int)cs.size();i++)wall[cs[i]]=1;vector<int> fr;for(int c=0;c<N;c++)if(!wall[c])fr.push_back(c);shuffle(fr.begin(),fr.end(),rng);for(int i=0;i<K;i++)tg.push_back(fr[i]);};
  vector<char> wall;vector<int> tg;fresh(wall,tg);
  if(argc>12){wall.assign(N,0);tg.clear();for(int r=0;r<R;r++)for(int q=0;q<S;q++){char ch=argv[12+r][q];int c=r*S+q;wall[c]=ch=='#';if(strchr("o*+",ch))tg.push_back(c);}}Res cur=eval(wall,tg);int stall=0;
  for(int it=0;it<iters;it++){
    if(cur.bd>=lo&&cur.bd<=hi){string sol=solution(cur.best);int mp=minPush(cur.best,tg);
      fprintf(stderr,"evals %ld\n",evals);printf("OK %d %d %s %s\n",cur.bd,mp,draw(cur.best,wall,tg).c_str(),sol.c_str());fflush(stdout);return 0;}
    if(stall>restart){fresh(wall,tg);cur=eval(wall,tg);stall=0;continue;}
    vector<char> w2=wall;vector<int> t2=tg;int kind=rng()%3;
    if(kind==0){vector<int> ws,es;for(int c=0;c<N;c++){if(sdir[c/S])continue;bool isTg=find(t2.begin(),t2.end(),c)!=t2.end();if(w2[c])ws.push_back(c);else if(!isTg)es.push_back(c);}
      if(ws.empty()||es.empty())continue;int a=ws[rng()%ws.size()],b=es[rng()%es.size()];w2[a]=0;w2[b]=1;}
    else{int i=rng()%K;int c,tries=0;do{c=rng()%N;tries++;}while((w2[c]||find(t2.begin(),t2.end(),c)!=t2.end())&&tries<1000);if(tries>=1000)continue;t2[i]=c;}
    Res r=eval(w2,t2);stall++;evals++;if(r.bd<0)continue;
    if(r.bd>=cur.bd&&r.bd<=hi){if(r.bd>cur.bd)stall=0;cur=r;wall=w2;tg=t2;}}
  printf("FAIL %d %s\n",cur.bd,cur.bd>0?draw(cur.best,wall,tg).c_str():"");}
