// Hill-climb a Carousel layout toward a target optimal length: mutate walls/targets, keep if not shorter.
// usage: hm ring:dir[,ring:dir](0-based) goalLen seed iters LIM ring1 ring2 ...   (moons/comet in the input are ignored)
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long u64;
int R,S,K,N;vector<int> nb,rd;mt19937_64 rng;
inline int rot(int c){int d=rd[c/S];return d?(c/S)*S+(c%S+d+S)%S:c;}
inline int unrot(int c){int d=rd[c/S];return d?(c/S)*S+(c%S-d+S)%S:c;}
u64 enc(int p,const array<int,5>&m,int ph){array<int,5> s=m;sort(s.begin(),s.begin()+K);u64 k=p;for(int i=0;i<K;i++)k|=(u64)s[i]<<(7*(i+1));return k|((u64)ph<<(7*(K+1)));}
void dec(u64 k,int&p,array<int,5>&m,int&ph){p=k&127;for(int i=0;i<K;i++)m[i]=(k>>(7*(i+1)))&127;ph=(k>>(7*(K+1)))&15;}
size_t LIM;
struct Res{int bd=-1,bp=0;string out;size_t sz=0;};
int overs=0;
// open-addressing table, reused between evaluations (cleared through the BFS queue)
static vector<u64> TK;static vector<uint16_t> TD;static vector<uint8_t> TP;static u64 TMASK;static vector<u64> Q;
static inline size_t slot(u64 k){u64 h=k*0x9E3779B97F4A7C15ULL;size_t i=h>>20&TMASK;while(TK[i]&&TK[i]!=k)i=(i+1)&TMASK;return i;}
Res eval(const vector<char>&wall,const vector<int>&tgv){Res res;array<int,5> tg;for(int i=0;i<K;i++)tg[i]=tgv[i];
  for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S,r*S+(s+S-1)%S,r+1<R?(r+1)*S+s:-1,r-1>=0?(r-1)*S+s:-1};for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}
  for(u64 k:Q){size_t i=slot(k);TK[i]=0;} // clear previous (note: deletion breaks probe chains, so rebuild fully instead)
  Q.clear();fill(TK.begin(),TK.end(),0ULL);
  array<int,5> g=tg;
  auto ins=[&](u64 k,int d,int p){size_t i=slot(k);if(TK[i])return false;TK[i]=k;TD[i]=d;TP[i]=p;Q.push_back(k);return true;};
  for(int ph=0;ph<S;ph++){vector<char> isT(N,0);for(int i=0;i<K;i++)isT[g[i]]=1;for(int p=0;p<N;p++)if(!wall[p]&&!isT[p])ins(enc(p,g,ph),0,0);for(int i=0;i<K;i++)g[i]=rot(g[i]);}
  u64 best=0;size_t h=0;
  while(h<Q.size()){u64 k=Q[h++];size_t si=slot(k);int dd=TD[si],pp=TP[si];int p,ph;array<int,5> m;dec(k,p,m,ph);
    if(ph==0&&(dd>res.bd||(dd==res.bd&&pp>res.bp))){
      bool onT=false;for(int i=0;i<K;i++)for(int j=0;j<K;j++)if(m[i]==tg[j])onT=true;
      if(!onT){res.bd=dd;res.bp=pp;best=k;}}
    int p2=unrot(p);array<int,5> m2;for(int i=0;i<K;i++)m2[i]=unrot(m[i]);int pph=(ph+S-1)%S;
    auto hasM=[&](int c){for(int i=0;i<K;i++)if(m2[i]==c)return i;return -1;};
    for(int d=0;d<4;d++){int od=d^1;int q0=nb[p2*4+od];if(q0<0||hasM(q0)>=0)continue;
      ins(enc(q0,m2,pph),dd+1,min(255,pp));
      int f=nb[p2*4+d];int mi=f>=0?hasM(f):-1;
      if(mi>=0){array<int,5> m3=m2;m3[mi]=p2;ins(enc(q0,m3,pph),dd+1,min(255,pp+1));}}
    if(Q.size()>LIM){overs++;return Res();}}
  res.sz=Q.size();
  if(res.bd<=0)return Res();
  int p,ph;array<int,5> m;dec(best,p,m,ph);vector<char> isT(N,0);for(int i=0;i<K;i++)isT[tg[i]]=1;
  string out;for(int r=0;r<R;r++){string row;for(int s=0;s<S;s++){int c=r*S+s;char ch='.';bool mm=false;for(int i=0;i<K;i++)if(m[i]==c)mm=true;
    if(wall[c])ch='#';else if(mm&&isT[c])ch='*';else if(mm)ch='$';else if(isT[c])ch=(c==p?'+':'o');else if(c==p)ch='@';row+=ch;}out+=(r?" ":"")+row;}
  res.out=out;return res;}
int main(int argc,char**argv){int goal=atoi(argv[2]);rng.seed(atoll(argv[3]));int iters=atoi(argv[4]);LIM=atoll(argv[5]);
  R=argc-6;S=strlen(argv[6]);N=R*S;{size_t cap=1;while(cap<LIM*2)cap<<=1;TK.assign(cap,0);TD.assign(cap,0);TP.assign(cap,0);TMASK=cap-1;Q.reserve(LIM+1000);}nb.assign(N*4,-1);rd.assign(R,0);{string sp=argv[1];stringstream ss(sp);string tok;while(getline(ss,tok,','))rd[stoi(tok.substr(0,tok.find(':')))]=stoi(tok.substr(tok.find(':')+1));}vector<char> wall(N);vector<int> tg;
  for(int r=0;r<R;r++)for(int s=0;s<S;s++){char ch=argv[6+r][s];int c=r*S+s;wall[c]=ch=='#';if(strchr("o*+",ch))tg.push_back(c);}
  K=tg.size();Res cur=eval(wall,tg);printf("start %d %d %s size=%zu\n",cur.bd,cur.bp,cur.out.c_str(),cur.sz);fflush(stdout);
  for(int it=0;it<iters&&cur.bd<goal;it++){vector<char> w2=wall;vector<int> t2=tg;int kind=rng()%3;
    auto rc=[&](){return (int)(rng()%N);};
    if(kind==0){vector<int> ws,es;for(int c=0;c<N;c++){if(rd[c/S])continue;bool isTg=find(t2.begin(),t2.end(),c)!=t2.end();if(w2[c])ws.push_back(c);else if(!isTg)es.push_back(c);}
      if(ws.empty()||es.empty())continue;int a=ws[rng()%ws.size()],b=es[rng()%es.size()];w2[a]=0;w2[b]=1;}
    else{int i=rng()%K;int c;int tries=0;do{c=rc();tries++;}while((w2[c]||find(t2.begin(),t2.end(),c)!=t2.end()||((rd[t2[i]/S]!=0)!=(rd[c/S]!=0)))&&tries<1000);if(tries>=1000)continue;t2[i]=c;}
    if(it%10==0){fprintf(stderr,"it %d overs %d cur %d\n",it,overs,cur.bd);}
    Res r=eval(w2,t2);if(r.bd<0)continue;
    if(r.bd>=cur.bd&&r.bd<=goal+15){bool up=r.bd>cur.bd;cur=r;wall=w2;tg=t2;if(up){printf("%d %d %d %s\n",it,cur.bd,cur.bp,cur.out.c_str());fflush(stdout);}}}
  printf("final %d %d %s\n",cur.bd,cur.bp,cur.out.c_str());}
