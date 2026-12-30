#pragma once
#include "cube.hpp"
namespace tc {// Coordinates
template<class A> int rankPerm(const A& a,int from,int n){
  int r=0; for(int i=0;i<n;i++){int k=0; for(int j=i+1;j<n;j++)k+=a[from+j]<a[from+i]; r=r*(n-i)+k;} return r;}
inline int twist(const Cube& c){int r=0; for(int i=0;i<7;i++)r=r*3+c.co[i]; return r;}
inline int flip(const Cube& c){int r=0; for(int i=0;i<11;i++)r=r*2+c.eo[i]; return r;}
inline int slice(const Cube& c){int r=0; for(int i=0;i<12;i++)if(c.ep[i]>=8)r|=1<<i; return r;}
inline int cperm(const Cube& c){return rankPerm(c.cp,0,8);}
inline int udperm(const Cube& c){return rankPerm(c.ep,0,8);}
inline int sperm(const Cube& c){return rankPerm(c.ep,8,4);}

const vector<int> ALL{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17};
const vector<int> URF{0,1,2,3,4,5,6,7,8};
const vector<int> P2{0,1,2,9,10,11,4,7,13,16};

struct Table {                    // move table, built by BFS over representative cubes
  int n; vector<int> t,ms; int start;
  Table(int n,int(*f)(const Cube&),const vector<int>& ms):n(n),t(n*18,-1),ms(ms),start(f(Cube{})){
    vector<char> seen(n); vector<Cube> q{Cube{}}; seen[start]=1;
    for(size_t h=0;h<q.size();h++){Cube c=q[h]; int a=f(c);
      for(int m:ms){Cube d=c*moves()[m]; int b=f(d); t[a*18+m]=b; if(!seen[b]){seen[b]=1;q.push_back(d);}}}
  }
  int operator()(int a,int m)const{return t[a*18+m];}
};
struct Prune {                    // exact distance in the (a,b) projection: admissible
  int nb; vector<int8_t> d;
  Prune(const Table& a,const Table* b,const vector<int>& ms):nb(b?b->n:1),d((size_t)a.n*nb,-1){
    vector<int> q{a.start*nb+(b?b->start:0)}; d[q[0]]=0;
    for(size_t h=0;h<q.size();h++){int x=q[h];
      for(int m:ms){int y=a(x/nb,m)*nb+(b?(*b)(x%nb,m):0); if(d[y]<0){d[y]=d[x]+1;q.push_back(y);}}}
  }
  int operator()(int a,int b=0)const{return d[(size_t)a*nb+b];}
};
}
