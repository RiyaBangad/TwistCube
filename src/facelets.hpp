// Sticker strings. Face order U R F D L B, each face row by row as seen from outside
// (U with B at the top, D with F at the top, side faces with U at the top).
// 3x3: 54 characters, any 6 symbols, centres define the scheme. 2x2: 24 of URFDLB.
#pragma once
#include <set>
#include "engine.hpp"
namespace tc {
const int CF[8][3]={{8,9,20},{6,18,38},{0,36,47},{2,45,11},{29,26,15},{27,44,24},{33,53,42},{35,17,51}};
const int EF[12][2]={{5,10},{7,19},{3,37},{1,46},{32,16},{28,25},{30,43},{34,52},{23,12},{21,41},{50,39},{48,14}};
const string FACES="URFDLB";
inline int stickerIndex(int i,int n){ int p=i%9; return n==3?i:i/9*4+p/6*2+(p%3)/2; }
inline char home(int i){return FACES[i/9];}
inline void fail(const string& why){throw std::invalid_argument(why);}

inline Cube fromFacelets(string s,int n){
  if(s.size()!=size_t(6*n*n)) fail("expected "+std::to_string(6*n*n)+" stickers, got "+std::to_string(s.size()));
  if(n==3){
    string centres; for(int f=0;f<6;f++)centres+=s[f*9+4];
    if(std::set<char>(centres.begin(),centres.end()).size()!=6) fail("the six centres must all differ");
    for(char& c:s){auto f=centres.find(c); if(f==string::npos)fail(string("colour matches no centre: ")+c); c=FACES[f];}
  }
  for(char f:FACES) if(std::count(s.begin(),s.end(),f)!=n*n)
    fail("each colour must appear exactly "+std::to_string(n*n)+" times");
  Cube c; int twistSum=0,flipSum=0; std::set<int> corners,edges;
  for(int i=0;i<8;i++){
    char col[3]; for(int k=0;k<3;k++)col[k]=s[stickerIndex(CF[i][k],n)];
    int o=0; while(o<3&&col[o]!='U'&&col[o]!='D')o++;
    int j=0; for(;j<8&&o<3;j++){bool same=true; for(int k=0;k<3;k++)same&=col[(o+k)%3]==home(CF[j][k]); if(same)break;}
    if(o==3||j==8) fail("impossible corner piece: "+string(col,3));
    if(!corners.insert(j).second) fail("duplicated corner piece: "+string(col,3));
    c.cp[i]=j; c.co[i]=o; twistSum+=o;
  }
  if(twistSum%3) fail("a single corner is twisted");
  if(n==2) return c;
  for(int i=0;i<12;i++){
    char a=s[EF[i][0]],b=s[EF[i][1]]; int j=0,o=-1;
    for(;j<12;j++){
      if(a==home(EF[j][0])&&b==home(EF[j][1])){o=0;break;}
      if(b==home(EF[j][0])&&a==home(EF[j][1])){o=1;break;}}
    if(o<0) fail(string("impossible edge piece: ")+a+b);
    if(!edges.insert(j).second) fail(string("duplicated edge piece: ")+a+b);
    c.ep[i]=j; c.eo[i]=o; flipSum+=o;
  }
  if(flipSum%2) fail("a single edge is flipped");
  auto parity=[](const auto& p){int x=0; for(size_t i=0;i<p.size();i++)for(size_t j=i+1;j<p.size();j++)x^=p[i]>p[j]; return x;};
  if(parity(c.cp)!=parity(c.ep)) fail("permutation parity error: two pieces are swapped");
  return c;
}

inline string toFacelets(const Cube& c,int n){
  string s(6*n*n,'?');
  if(n==3) for(int f=0;f<6;f++)s[f*9+4]=FACES[f];
  for(int i=0;i<8;i++)for(int k=0;k<3;k++)s[stickerIndex(CF[i][(k+c.co[i])%3],n)]=home(CF[c.cp[i]][k]);
  if(n==3) for(int i=0;i<12;i++)for(int k=0;k<2;k++)s[EF[i][(k+c.eo[i])%2]]=home(EF[c.ep[i]][k]);
  return s;
}
}
