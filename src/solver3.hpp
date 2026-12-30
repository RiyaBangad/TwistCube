#pragma once
#include "solver2.hpp"
namespace tc {// ---------- 3x3 two-phase ----------
struct Solver3 {
  Table T{2187,twist,ALL},F{2048,flip,ALL},S{4096,slice,ALL},
        C{40320,cperm,ALL},E{40320,udperm,P2},Q{24,sperm,P2};
  Prune pt{T,&S,ALL},pf{F,&S,ALL},pc{C,&Q,P2},pe{E,&Q,P2};

  // improved=false stops at the first solution; true keeps shortening it until the budget ends
  Result solve(const Cube& cube,bool improved=false,double timeMs=10000){
    Result R; Timer clock; vector<int> path; int best=INT_MAX; bool done=false;
    auto tick=[&]{R.peak=std::max(R.peak,path.size()); R.depth=std::max(R.depth,(int)path.size()); if(++R.generated%1024==0&&clock.ms()>timeMs)throw Limit{};};
    auto skip=[&](int m){if(path.empty())return false; int f=m/3,l=path.back()/3; return f==l||f+3==l;};
    std::function<bool(int,int,int,int)> two=[&](int c,int e,int q,int left){
      if(!left)return c==0&&e==0&&q==0;
      if(std::max(pc(c,q),pe(e,q))>left)return false;
      R.expanded++;
      for(int m:P2){if(skip(m))continue; path.push_back(m); tick();
        if(two(C(c,m),E(e,m),Q(q,m),left-1))return true; path.pop_back();}
      return false;};
    std::function<void(int,int,int,int)> one=[&](int t,int f,int s,int left){
      if(done)return;
      if(!left){
        if(t||f||s!=S.start)return;
        if(!path.empty()&&std::count(P2.begin(),P2.end(),path.back()))return;
        Cube c=applyMoves(cube,path); int n1=path.size();
        for(int d=0;d<=std::min(12,best-1-n1);d++)
          if(two(cperm(c),udperm(c),sperm(c),d)){
            best=path.size(); R.path=path; R.ok=true; R.phase1=n1;
            path.resize(n1); done=!improved; return;}
        return;}
      if(std::max(pt(t,s),pf(f,s))>left)return;
      R.expanded++;
      for(int m:ALL){if(skip(m))continue; path.push_back(m); tick();
        one(T(t,m),F(f,m),S(s,m),left-1); path.pop_back(); if(done)return;}
    };
    try{for(int d=0;d<=20&&d<best&&!done;d++)one(twist(cube),flip(cube),slice(cube),d);}
    catch(const Limit&){if(!R.ok)R.status="limit reached";}
    R.ms=clock.ms();
    if(R.ok){R.ok=applyMoves(cube,R.path)==Cube{}; R.status=R.ok?"verified, two-phase":"verification failed";}
    return R;
  }
};
}
