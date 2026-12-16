// Orbitals level generator: random layout, reverse BFS from the solved state,
// pick the start state farthest (in optimal moves) from being solved.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int R,S,K,NW,N; vector<int> nb; // nb[c*4+d] = neighbour or -1
mt19937_64 rng;
u64 enc(int p, array<int,5>& m){ array<int,5> s=m; sort(s.begin(),s.begin()+K); u64 k=p; for(int i=0;i<K;i++) k|=(u64)s[i]<<(7*(i+1)); return k;}
void dec(u64 k,int&p,array<int,5>&m){p=k&127;for(int i=0;i<K;i++)m[i]=(k>>(7*(i+1)))&127;}
int main(int argc,char**argv){
  R=atoi(argv[1]);S=atoi(argv[2]);K=atoi(argv[3]);NW=atoi(argv[4]);int tries=atoi(argv[5]);rng.seed(atoll(argv[6]));
  size_t LIM=argc>7?atoll(argv[7]):6000000;
  N=R*S; nb.assign(N*4,-1);
  for(int t=0;t<tries;t++){
    vector<int> cells(N); iota(cells.begin(),cells.end(),0); shuffle(cells.begin(),cells.end(),rng);
    vector<char> wall(N,0); for(int i=0;i<NW;i++)wall[cells[i]]=1;
    array<int,5> tg; for(int i=0;i<K;i++)tg[i]=cells[NW+i];
    for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S, r*S+(s+S-1)%S, r+1<R?(r+1)*S+s:-1, r-1>=0?(r-1)*S+s:-1};
      for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}
    // reverse BFS
    unordered_map<u64,pair<int,int>> D; D.reserve(1<<20); deque<u64> q;
    vector<char> isT(N,0); for(int i=0;i<K;i++)isT[tg[i]]=1;
    for(int p=0;p<N;p++) if(!wall[p]&&!isT[p]){u64 k=enc(p,tg);D[k]={0,0};q.push_back(k);}
    bool over=false; u64 best=0;int bd=-1,bp=0;
    while(!q.empty()){u64 k=q.front();q.pop_front();auto [dd,pp]=D[k];int p;array<int,5> m;dec(k,p,m);
      if(dd>bd||(dd==bd&&pp>bp)){bd=dd;bp=pp;best=k;}
      auto hasM=[&](int c){for(int i=0;i<K;i++)if(m[i]==c)return i;return -1;};
      for(int d=0;d<4;d++){ // reverse of a forward step in direction d: previous player pos q0 = p - d
        int od=d^1; // opposite direction index: 0<->1, 2<->3
        int q0=nb[p*4+od]; if(q0<0||hasM(q0)>=0)continue;
        {u64 nk=enc(q0,m); if(!D.count(nk)){D[nk]={dd+1,pp};q.push_back(nk);}}
        int f=nb[p*4+d]; int mi=f>=0?hasM(f):-1;
        if(mi>=0){array<int,5> m2=m;m2[mi]=p;u64 nk=enc(q0,m2);if(!D.count(nk)){D[nk]={dd+1,pp+1};q.push_back(nk);}}
      }
      if(D.size()>LIM){over=true;break;}
    }
    if(over||bd<=0)continue;
    int p;array<int,5> m;dec(best,p,m);
    // check start isn't partially trivial: require no moon already on target
    int onT=0;for(int i=0;i<K;i++)if(isT[m[i]])onT++;
    string out;for(int r=0;r<R;r++){string row;for(int s=0;s<S;s++){int c=r*S+s;char ch='.';bool mm=false;for(int i=0;i<K;i++)if(m[i]==c)mm=true;
      if(wall[c])ch='#';else if(mm&&isT[c])ch='*';else if(mm)ch='$';else if(isT[c])ch=(c==p?'+':'o');else if(c==p)ch='@';row+=ch;}
      out+=(r?" ":"")+row;}
    printf("%d %d %d %d %d %d %d %s\n",bd,bp,onT,R,S,K,NW,out.c_str());fflush(stdout);
  }
}
