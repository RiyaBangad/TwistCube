// TwistCube engine. Cubie model: corners URF UFL ULB UBR DFR DLF DBL DRB,
// edges UR UF UL UB DR DF DL DB FR FL BL BR. Moves: face*3+power, faces URFDLB.
#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <climits>
#include <cstdint>
#include <functional>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
namespace tc {
using std::vector; using std::string;
struct Cube {
  std::array<int,8> cp{0,1,2,3,4,5,6,7}, co{};
  std::array<int,12> ep{0,1,2,3,4,5,6,7,8,9,10,11}, eo{};
  Cube operator*(const Cube& b) const {          // apply b after *this
    Cube r;
    for(int i=0;i<8;i++){r.cp[i]=cp[b.cp[i]]; r.co[i]=(co[b.cp[i]]+b.co[i])%3;}
    for(int i=0;i<12;i++){r.ep[i]=ep[b.ep[i]]; r.eo[i]=(eo[b.ep[i]]+b.eo[i])%2;}
    return r;
  }
  bool cornersEq(const Cube& o) const {return cp==o.cp&&co==o.co;}
  bool operator==(const Cube& o) const {return cornersEq(o)&&ep==o.ep&&eo==o.eo;}
};
inline const vector<Cube>& moves(){
  static const vector<Cube> m=[]{
    const Cube base[6]={
     {{3,0,1,2,4,5,6,7},{},{3,0,1,2,4,5,6,7,8,9,10,11},{}},
     {{4,1,2,0,7,5,6,3},{2,0,0,1,1,0,0,2},{8,1,2,3,11,5,6,7,4,9,10,0},{}},
     {{1,5,2,3,0,4,6,7},{1,2,0,0,2,1,0,0},{0,9,2,3,4,8,6,7,1,5,10,11},{0,1,0,0,0,1,0,0,1,1,0,0}},
     {{0,1,2,3,5,6,7,4},{},{0,1,2,3,5,6,7,4,8,9,10,11},{}},
     {{0,2,6,3,4,1,5,7},{0,1,2,0,0,2,1,0},{0,1,10,3,4,5,9,7,8,2,6,11},{}},
     {{0,1,3,7,4,5,2,6},{0,0,1,2,0,0,2,1},{0,1,2,11,4,5,6,10,8,9,3,7},{0,0,0,1,0,0,0,1,0,0,1,1}}};
    vector<Cube> v;
    for(auto& b:base){Cube c; for(int p=0;p<3;p++){c=c*b; v.push_back(c);}}
    return v;}();
  return m;
}
inline string name(int m){return string(1,"URFDLB"[m/3])+(m%3==1?"2":m%3==2?"'":"");}
inline vector<int> parse(const string& s){
  std::istringstream in(s); string t; vector<int> out;
  while(in>>t){int m=0; while(m<18&&name(m)!=t)m++;
    if(m==18) throw std::invalid_argument("bad move: "+t); out.push_back(m);}
  return out;
}
inline Cube applyMoves(Cube c,const vector<int>& s){for(int m:s)c=c*moves()[m]; return c;}
}
