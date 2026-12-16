// Carousel generator with several turning rings. usage: gm R S K NW tries seed LIM ring:dir[,ring:dir...] (0-based rings)
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long u64;
int R,S,K,NW,N;vector<int> nb,rd;mt19937_64 rng;
inline int rot(int c){int d=rd[c/S];return d?(c/S)*S+(c%S+d+S)%S:c;}
inline int unrot(int c){int d=rd[c/S];return d?(c/S)*S+(c%S-d+S)%S:c;}
u64 enc(int p,const array<int,5>&m,int ph){array<int,5> s=m;sort(s.begin(),s.begin()+K);u64 k=p;for(int i=0;i<K;i++)k|=(u64)s[i]<<(7*(i+1));return k|((u64)ph<<(7*(K+1)));}
void dec(u64 k,int&p,array<int,5>&m,int&ph){p=k&127;for(int i=0;i<K;i++)m[i]=(k>>(7*(i+1)))&127;ph=(k>>(7*(K+1)))&15;}
int main(int argc,char**argv){R=atoi(argv[1]);S=atoi(argv[2]);K=atoi(argv[3]);NW=atoi(argv[4]);int tries=atoi(argv[5]);rng.seed(atoll(argv[6]));size_t LIM=atoll(argv[7]);
  rd.assign(R,0);vector<int> spinRings;{string sp=argv[8];stringstream ss(sp);string tok;while(getline(ss,tok,',')){int r=stoi(tok.substr(0,tok.find(':'))),d=stoi(tok.substr(tok.find(':')+1));rd[r]=d;spinRings.push_back(r);}}
  N=R*S;nb.assign(N*4,-1);
  for(int t=0;t<tries;t++){vector<int> off;for(int c=0;c<N;c++)if(!rd[c/S])off.push_back(c);shuffle(off.begin(),off.end(),rng);
    vector<char> wall(N,0);for(int i=0;i<NW;i++)wall[off[i]]=1;
    array<int,5> tg;int ti=0;for(int r:spinRings){if(ti<K)tg[ti++]=r*S+rng()%S;}
    for(int i=NW;ti<K;i++)tg[ti++]=off[i];
    for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S,r*S+(s+S-1)%S,r+1<R?(r+1)*S+s:-1,r-1>=0?(r-1)*S+s:-1};for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}
    unordered_map<u64,pair<int,int>> D;D.reserve(1<<20);deque<u64> q;array<int,5> g=tg;
    for(int ph=0;ph<S;ph++){vector<char> isT(N,0);for(int i=0;i<K;i++)isT[g[i]]=1;for(int p=0;p<N;p++)if(!wall[p]&&!isT[p]){u64 k=enc(p,g,ph);D[k]={0,0};q.push_back(k);}for(int i=0;i<K;i++)g[i]=rot(g[i]);}
    bool over=false;u64 best=0;int bd=-1,bp=0;
    vector<char> isT0(N,0);for(int i=0;i<K;i++)isT0[tg[i]]=1;
    while(!q.empty()){u64 k=q.front();q.pop_front();auto [dd,pp]=D[k];int p,ph;array<int,5> m;dec(k,p,m,ph);
      if(ph==0&&(dd>bd||(dd==bd&&pp>bp))){bool onT=false;for(int i=0;i<K;i++)if(isT0[m[i]])onT=true;if(!onT){bd=dd;bp=pp;best=k;}}
      int p2=unrot(p);array<int,5> m2;for(int i=0;i<K;i++)m2[i]=unrot(m[i]);int pph=(ph+S-1)%S;
      auto hasM=[&](int c){for(int i=0;i<K;i++)if(m2[i]==c)return i;return -1;};
      for(int d=0;d<4;d++){int od=d^1;int q0=nb[p2*4+od];if(q0<0||hasM(q0)>=0)continue;
        {u64 nk=enc(q0,m2,pph);if(!D.count(nk)){D[nk]={dd+1,pp};q.push_back(nk);}}
        int f=nb[p2*4+d];int mi=f>=0?hasM(f):-1;if(mi>=0){array<int,5> m3=m2;m3[mi]=p2;u64 nk=enc(q0,m3,pph);if(!D.count(nk)){D[nk]={dd+1,pp+1};q.push_back(nk);}}}
      if(D.size()>LIM){over=true;break;}}
    if(over||bd<=0)continue;int p,ph;array<int,5> m;dec(best,p,m,ph);
    string out;for(int r=0;r<R;r++){string row;for(int s=0;s<S;s++){int c=r*S+s;char ch='.';bool mm=false;for(int i=0;i<K;i++)if(m[i]==c)mm=true;
      if(wall[c])ch='#';else if(mm&&isT0[c])ch='*';else if(mm)ch='$';else if(isT0[c])ch=(c==p?'+':'o');else if(c==p)ch='@';row+=ch;}out+=(r?" ":"")+row;}
    printf("%d %d %s\n",bd,bp,out.c_str());fflush(stdout);}}
