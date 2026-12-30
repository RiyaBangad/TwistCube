#include <cstdlib>
#include <iostream>
#include "facelets.hpp"
// twistcube <2|3> <algorithm|mode|state> <scramble or f:stickers> [heuristic | moves for state]
int main(int argc,char** argv){
  if(argc<4){std::cerr<<"usage: twistcube <2|3> <bfs|dfs|iddfs|bibfs|astar|idastar|smart|standard|improved|state> <input> [heuristic|moves]\n"; return 2;}
  try{
    std::string size=argv[1],algo=argv[2],in=argv[3],extra=argc>4?argv[4]:"";
    if(size!="2"&&size!="3")throw std::invalid_argument("size must be 2 or 3");
    int n=size=="2"?2:3;
    tc::Cube c=in.rfind("f:",0)==0?tc::fromFacelets(in.substr(2),n):tc::applyMoves({},tc::parse(in));
    if(algo=="state"){   // validate, then apply optional moves
      std::cout<<"{\"facelets\":\""<<tc::toFacelets(tc::applyMoves(c,tc::parse(extra)),n)<<"\"}\n"; return 0;}
    tc::Result r; tc::Timer total; double init=0;
    auto limit=[](const char* k,double d){const char* v=std::getenv(k); return v&&*v?std::stod(v):d;};
    if(n==2){tc::Solver2 s; init=total.ms(); r=s.solve(c,algo,extra.empty()?"combined":extra,limit("TWISTCUBE_TIME_MS",20000),(long)limit("TWISTCUBE_MAX_NODES",20000000));}
    else if(algo=="standard"||algo=="improved"){tc::Solver3 s; init=total.ms(); r=s.solve(c,algo=="improved",limit("TWISTCUBE_TIME_MS",10000));}
    else throw std::invalid_argument("3x3 supports standard or improved");
    if(n==3)r.used=algo;
    std::cout<<"{\"algorithm_used\":\""<<r.used<<"\",\"solved\":"<<(r.ok?"true":"false")<<",\"status\":\""<<r.status<<"\",\"solution\":[";
    for(size_t i=0;i<r.path.size();i++)std::cout<<(i?",":"")<<'"'<<tc::name(r.path[i])<<'"';
    std::cout<<"],\"move_count\":"<<r.path.size()<<",\"search_ms\":"<<r.ms<<",\"nodes_generated\":"<<r.generated
      <<",\"nodes_expanded\":"<<r.expanded<<",\"peak_stored\":"<<r.peak<<",\"max_depth\":"<<r.depth<<",\"init_ms\":"<<init<<",\"total_ms\":"<<total.ms();
    if(n==3&&r.ok)std::cout<<",\"phase1_moves\":"<<r.phase1<<",\"phase2_moves\":"<<r.path.size()-r.phase1;
    std::cout<<"}\n"; return 0;
  }catch(const std::exception& e){std::cerr<<e.what()<<'\n'; return 2;}
}
