// Orbitals Carousel level generator: one ring (SR, 0-based) turns one sector clockwise after every move,
// carrying moons, targets and the comet on it. Reverse BFS from every solved state (all phases),
// then pick the phase-0 start farthest from solved.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int R,S,K,NW,N,SR,NTS; vector<int> nb;
mt19937_64 rng;
inline int rot(int c){return c/S==SR?SR*S+(c%S+1)%S:c;}
inline int unrot(int c){return c/S==SR?SR*S+(c%S+S-1)%S:c;}
u64 enc(int p,const array<int,5>&m,int ph){array<int,5> s=m;sort(s.begin(),s.begin()+K);u64 k=p;for(int i=0;i<K;i++)k|=(u64)s[i]<<(7*(i+1));k|=(u64)ph<<(7*(K+1));return k;}
void dec(u64 k,int&p,array<int,5>&m,int&ph){p=k&127;for(int i=0;i<K;i++)m[i]=(k>>(7*(i+1)))&127;ph=(k>>(7*(K+1)))&15;}
int main(int argc,char**argv){
  R=atoi(argv[1]);S=atoi(argv[2]);K=atoi(argv[3]);NW=atoi(argv[4]);SR=atoi(argv[5]);NTS=atoi(argv[6]);int tries=atoi(argv[7]);rng.seed(atoll(argv[8]));
  size_t LIM=argc>9?atoll(argv[9]):20000000;
  N=R*S;nb.assign(N*4,-1);
  for(int t=0;t<tries;t++){
    vector<int> off,on;for(int c=0;c<N;c++)(c/S==SR?on:off).push_back(c);
    shuffle(off.begin(),off.end(),rng);shuffle(on.begin(),on.end(),rng);
    vector<char> wall(N,0);for(int i=0;i<NW;i++)wall[off[i]]=1;
    array<int,5> tg;for(int i=0;i<NTS;i++)tg[i]=on[i];for(int i=NTS;i<K;i++)tg[i]=off[NW+i-NTS];
    for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S,r*S+(s+S-1)%S,r+1<R?(r+1)*S+s:-1,r-1>=0?(r-1)*S+s:-1};
      for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}
    unordered_map<u64,pair<int,int>> D;D.reserve(1<<22);deque<u64> q;
    array<int,5> g=tg;
    for(int ph=0;ph<S;ph++){ // targets after ph turns
      vector<char> isT(N,0);for(int i=0;i<K;i++)isT[g[i]]=1;
      for(int p=0;p<N;p++)if(!wall[p]&&!isT[p]){u64 k=enc(p,g,ph);D[k]={0,0};q.push_back(k);}
      for(int i=0;i<K;i++)g[i]=rot(g[i]);}
    bool over=false;u64 best=0;int bd=-1,bp=0;
    while(!q.empty()){u64 k=q.front();q.pop_front();auto [dd,pp]=D[k];int p,ph;array<int,5> m;dec(k,p,m,ph);
      if(ph==0&&(dd>bd||(dd==bd&&pp>bp))){bd=dd;bp=pp;best=k;}
      // undo the turn first
      int p2=unrot(p);array<int,5> m2;for(int i=0;i<K;i++)m2[i]=unrot(m[i]);int pph=(ph+S-1)%S;
      auto hasM=[&](int c){for(int i=0;i<K;i++)if(m2[i]==c)return i;return -1;};
      for(int d=0;d<4;d++){int od=d^1;int q0=nb[p2*4+od];if(q0<0||hasM(q0)>=0)continue;
        {u64 nk=enc(q0,m2,pph);if(!D.count(nk)){D[nk]={dd+1,pp};q.push_back(nk);}}
        int f=nb[p2*4+d];int mi=f>=0?hasM(f):-1;
        if(mi>=0){array<int,5> m3=m2;m3[mi]=p2;u64 nk=enc(q0,m3,pph);if(!D.count(nk)){D[nk]={dd+1,pp+1};q.push_back(nk);}}}
      if(D.size()>LIM){over=true;break;}}
    if(over||bd<=0)continue;
    int p,ph;array<int,5> m;dec(best,p,m,ph);
    vector<char> isT(N,0);for(int i=0;i<K;i++)isT[tg[i]]=1;
    int onT=0;for(int i=0;i<K;i++)if(isT[m[i]])onT++;
    int mOnSR=0;for(int i=0;i<K;i++)if(m[i]/S==SR)mOnSR++;
    string out;for(int r=0;r<R;r++){string row;for(int s=0;s<S;s++){int c=r*S+s;char ch='.';bool mm=false;for(int i=0;i<K;i++)if(m[i]==c)mm=true;
      if(wall[c])ch='#';else if(mm&&isT[c])ch='*';else if(mm)ch='$';else if(isT[c])ch=(c==p?'+':'o');else if(c==p)ch='@';row+=ch;}
      out+=(r?" ":"")+row;}
    printf("%d %d %d %d %zu %s\n",bd,bp,onT,mOnSR,D.size(),out.c_str());fflush(stdout);}
}
