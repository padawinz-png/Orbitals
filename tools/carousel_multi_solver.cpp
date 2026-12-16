// Forward BFS solver for a Carousel layout: prints the shortest move string (0 cw,1 ccw,2 out,3 in).
// usage: fs SR(0-based) ring1 ring2 ...
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long u64;
int R,S,K,N;vector<int> nb,rd;
inline int rot(int c){int d=rd[c/S];return d?(c/S)*S+(c%S+d+S)%S:c;}
u64 enc(int p,vector<int> m,int ph){sort(m.begin(),m.end());u64 k=p;for(int i=0;i<K;i++)k|=(u64)m[i]<<(7*(i+1));return k|((u64)ph<<(7*(K+1)));}
int main(int argc,char**argv){R=argc-2;S=strlen(argv[2]);N=R*S;rd.assign(R,0);{string sp=argv[1];stringstream ss(sp);string tok;while(getline(ss,tok,','))rd[stoi(tok.substr(0,tok.find(':')))]=stoi(tok.substr(tok.find(':')+1));}vector<char> wall(N);vector<int> tg,m;int p=-1;
  for(int r=0;r<R;r++)for(int s=0;s<S;s++){char ch=argv[2+r][s];int c=r*S+s;wall[c]=ch=='#';if(strchr("o*+",ch))tg.push_back(c);if(strchr("$*",ch))m.push_back(c);if(ch=='@'||ch=='+')p=c;}
  K=m.size();nb.assign(N*4,-1);
  for(int c=0;c<N;c++){int r=c/S,s=c%S;int n[4]={r*S+(s+1)%S,r*S+(s+S-1)%S,r+1<R?(r+1)*S+s:-1,r-1>=0?(r-1)*S+s:-1};for(int d=0;d<4;d++)nb[c*4+d]=(n[d]>=0&&!wall[n[d]])?n[d]:-1;}
  vector<u64> goal(S);{vector<int> g=tg;for(int ph=0;ph<S;ph++){vector<int> s2=g;sort(s2.begin(),s2.end());u64 k=0;for(int i=0;i<K;i++)k|=(u64)s2[i]<<(7*(i+1));goal[ph]=k;for(auto&x:g)x=rot(x);}}
  unordered_map<u64,pair<u64,int>> par;deque<u64> q;u64 st=enc(p,m,0);par[st]={st,-1};q.push_back(st);
  u64 mask=(1ULL<<(7*(K+1)))-1;
  while(!q.empty()){u64 k=q.front();q.pop_front();int ph=k>>(7*(K+1));if(((k&mask)&~127ULL)==goal[ph]&&k!=st){string path;u64 c=k;while(par[c].second>=0){path+=char('0'+par[c].second);c=par[c].first;}reverse(path.begin(),path.end());printf("%zu %s\n",path.size(),path.c_str());return 0;}
    int pp=k&127;vector<int> mm(K);for(int i=0;i<K;i++)mm[i]=(k>>(7*(i+1)))&127;
    for(int d=0;d<4;d++){int n=nb[pp*4+d];if(n<0)continue;vector<int> m2=mm;int hit=-1;for(int i=0;i<K;i++)if(m2[i]==n)hit=i;
      if(hit>=0){int n2=nb[n*4+d];if(n2<0)continue;bool bad=false;for(int i=0;i<K;i++)if(m2[i]==n2)bad=true;if(bad)continue;m2[hit]=n2;}
      for(auto&x:m2)x=rot(x);u64 nk=enc(rot(n),m2,(ph+1)%S);if(par.count(nk))continue;par[nk]={k,d};q.push_back(nk);}}
  printf("none\n");}
