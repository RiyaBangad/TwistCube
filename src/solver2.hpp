#pragma once
#include "result.hpp"
namespace tc {// ---------- 2x2 ----------
struct Solver2 {
  Table P{40320,cperm,ALL}, T{2187,twist,ALL};
  Prune hp{P,nullptr,URF}, ht{T,nullptr,URF};
  int next(int s,int m)const{return P(s/2187,m)*2187+T(s%2187,m);}
  static int inv(int m){return m-m%3+2-m%3;}

  Result solve(const Cube& input,string algo,string heur="combined",double timeMs=20000,long maxNodes=20000000){
    // Rotate the cube so the DBL corner is home; then only U,R,F are needed.
    const auto& M=moves();
    vector<Cube> rot{Cube{}};
    for(size_t i=0;i<rot.size();i++) for(Cube g:{M[0]*M[11], M[3]*M[14]}){   // U D', R L'
      Cube x=rot[i]*g; if(std::none_of(rot.begin(),rot.end(),[&](const Cube& c){return c.cornersEq(x);}))rot.push_back(x);}
    Cube r,ri,norm;
    for(auto& x:rot){Cube y=input*x; if(y.cp[6]==6&&y.co[6]==0){r=x;norm=y;}}
    for(auto& x:rot) if((r*x).cornersEq(Cube{})) ri=x;
    const int start=cperm(norm)*2187+twist(norm), goal=0;
    auto h=[&](int s){int a=hp(s/2187),b=ht(s%2187);
      return heur=="perm"?a:heur=="orient"?b:std::max(a,b);};
    if(algo=="smart") algo=h(start)<=4?"bibfs":"idastar";
    Result R; R.used=algo; Timer clock; vector<int> path;
    auto tick=[&](size_t stored){R.peak=std::max(R.peak,stored);
      if(R.generated>maxNodes||(R.generated%1024==0&&clock.ms()>timeMs))throw Limit{};};
    using Map=std::unordered_map<int,std::pair<int,int>>;   // node -> parent, move
    auto trace=[](Map& m,int s){vector<int> p; while(m[s].second>=0){p.push_back(m[s].second); s=m[s].first;} return p;};
    try{
      if(start==goal){R.ok=true;}
      else if(algo=="bfs"){
        Map seen{{start,{-1,-1}}}; vector<int> q{start};
        size_t end=1; int level=0;
        for(size_t i=0;i<q.size()&&!R.ok;i++){R.expanded++; if(i==end){level++;end=q.size();} R.depth=level+1;
          for(int m:URF){int t=next(q[i],m); R.generated++;
            if(seen.emplace(t,std::make_pair(q[i],m)).second){q.push_back(t); if(t==goal){path=trace(seen,t);std::reverse(path.begin(),path.end());R.ok=true;break;}}
            tick(seen.size());}}
      } else if(algo=="bibfs"){
        Map side[2]={{{start,{-1,-1}}},{{goal,{-1,-1}}}}; vector<int> front[2]={{start},{goal}}; int levels[2]={0,0};
        while(!R.ok&&!front[0].empty()&&!front[1].empty()){
          int k=front[0].size()<=front[1].size()?0:1; vector<int> nxt; levels[k]++; R.depth=levels[0]+levels[1];
          for(int s:front[k]){R.expanded++;
            for(int m:URF){int t=next(s,m); R.generated++;
              if(side[k].emplace(t,std::make_pair(s,m)).second){nxt.push_back(t);
                if(side[1-k].count(t)){path=trace(side[0],t); std::reverse(path.begin(),path.end());
                  for(int x:trace(side[1],t))path.push_back(inv(x)); R.ok=true;}}
              tick(side[0].size()+side[1].size()); if(R.ok)break;}
            if(R.ok)break;}
          front[k]=nxt;}
      } else if(algo=="astar"){
        using N=std::pair<int,std::pair<int,int>>;        // f, (-g, node)
        std::priority_queue<N,vector<N>,std::greater<N>> open; Map seen{{start,{-1,-1}}};
        std::unordered_map<int,int> g{{start,0}}; open.push({h(start),{0,start}});
        while(!open.empty()){auto [f,p]=open.top(); open.pop(); int d=-p.first,s=p.second;
          if(d>g[s])continue;
          if(s==goal){path=trace(seen,s);std::reverse(path.begin(),path.end());R.ok=true;break;}
          R.expanded++; R.depth=std::max(R.depth,d);
          for(int m:URF){int t=next(s,m); R.generated++; auto it=g.find(t);
            if(it==g.end()||d+1<it->second){g[t]=d+1; seen[t]={s,m}; open.push({d+1+h(t),{-(d+1),t}});}
            tick(g.size()+open.size());}}
      } else if(algo=="dfs"||algo=="iddfs"||algo=="idastar"){
        bool memo=algo=="dfs",useH=algo=="idastar"; std::unordered_map<int,int> best;
        std::function<bool(int,int,int)> go=[&](int s,int left,int last){
          if(s==goal)return true;
          if(!left||(useH&&h(s)>left))return false;
          if(memo){auto& b=best[s]; if(b>=left)return false; b=left;}
          R.expanded++;
          for(int m:URF){if(!memo&&m/3==last)continue;
            int t=next(s,m); R.generated++; path.push_back(m); R.depth=std::max(R.depth,(int)path.size());
            tick(best.size()+path.size());
            if(go(t,left-1,m/3))return true; path.pop_back();}
          return false;};
        for(int d=memo?11:1;d<=11&&!R.ok;d++)R.ok=go(start,d,-1);
      } else throw std::invalid_argument("unknown algorithm: "+algo);
    }catch(const Limit&){R.status="limit reached";}
    R.ms=clock.ms(); R.depth=std::max(R.depth,(int)path.size());
    if(R.ok){
      for(int m:path){Cube c=r*M[m]*ri; for(int k=0;k<18;k++)if(M[k].cornersEq(c)){R.path.push_back(k);break;}}
      Cube end=applyMoves(input,R.path);
      R.ok=std::any_of(rot.begin(),rot.end(),[&](const Cube& c){return c.cornersEq(end);});
      R.status=(R.ok?"verified, ":"verification failed, ")+algo;
    }
    return R;
  }
};
}
