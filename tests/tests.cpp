#include <iostream>
#include <random>
#include "facelets.hpp"
using namespace tc;
#define CHECK(x) if(!(x)){std::cerr<<"FAIL line "<<__LINE__<<'\n';return 1;}
int main(){
  for(int m=0;m<18;m++){
    CHECK((moves()[m]*moves()[m-m%3+2-m%3])==Cube{});
    Cube c; for(int i=0;i<4;i++)c=c*moves()[m]; CHECK(c==Cube{});
  }
  std::mt19937 rng(42);
  auto scramble=[&](int n){vector<int> s; for(int i=0;i<n;i++)s.push_back(rng()%18); return applyMoves({},s);};
  Solver2 two;
  // Generous limits, so correctness checks do not depend on machine speed.
  const double T=600000; const long N=2000000000;
  auto run=[&](const Cube& c,const std::string& a){return two.solve(c,a,"combined",T,N);};
  CHECK(two.solve({}, "idastar").path.empty());
  for(int i=0;i<20;i++){
    Cube c=scramble(i<10?5:25); auto ref=run(c,"bfs"); CHECK(ref.ok);
    for(auto a:{"bibfs","astar","idastar","iddfs"}){// IDDFS is exponential on deep states: cap its nodes and accept only that outcome.
      auto r=std::string(a)=="iddfs"?two.solve(c,a,"combined",T,i<10?N:2000000):run(c,a);
      if(i>=10&&std::string(a)=="iddfs"&&r.status=="limit reached")continue; CHECK(r.ok&&r.path.size()==ref.path.size());}
    CHECK(run(c,"dfs").ok);
  }
  Cube deep=scramble(25);
  auto byNodes=two.solve(deep,"bfs","combined",T,10);
  CHECK(!byNodes.ok&&byNodes.status=="limit reached"&&byNodes.path.empty());
  auto byTime=two.solve(deep,"bfs","combined",0,N);
  CHECK(!byTime.ok&&byTime.status=="limit reached"&&byTime.path.empty());
  CHECK(two.solve(scramble(3),"smart").used=="bibfs");
  Solver3 three;
  CHECK(three.solve({}).path.empty());
  double worst=0; size_t longest=0;
  for(int i=0;i<50;i++){auto r=three.solve(scramble(30),false,T); CHECK(r.ok&&r.peak>0&&r.depth>0);
    worst=std::max(worst,r.ms); longest=std::max(longest,r.path.size());}
  for(int i=0;i<200;i++){ Cube c=scramble(30);
    CHECK(fromFacelets(toFacelets(c,3),3)==c); CHECK(fromFacelets(toFacelets(c,2),2).cornersEq(c)); }
  auto rejects=[](const std::string& s,int n){try{fromFacelets(s,n);}catch(const std::invalid_argument&){return true;} return false;};
  for(int n:{2,3}){
    Cube t; t.co[0]=1; CHECK(rejects(toFacelets(t,n),n));
    std::string s=toFacelets({},n); s[0]='R'; CHECK(rejects(s,n)); CHECK(rejects("UUU",n));
  }
  Cube flipped; flipped.eo[0]=1; CHECK(rejects(toFacelets(flipped,3),3));
  Cube swapped; std::swap(swapped.cp[0],swapped.cp[1]);
  CHECK(rejects(toFacelets(swapped,3),3));
  Cube s2=fromFacelets(toFacelets(swapped,2),2);   // legal on a 2x2
  CHECK(two.solve(s2,"idastar").ok);
  CHECK(three.solve(fromFacelets(toFacelets(scramble(30),3),3)).ok);
  std::cout<<"all tests passed; 3x3 worst ms "<<worst<<", longest "<<longest<<'\n';
}
