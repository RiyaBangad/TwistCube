#pragma once
#include "tables.hpp"
namespace tc {struct Result {
  bool ok=false; string used; string status="not found"; vector<int> path;
  long generated=0,expanded=0; size_t peak=0; int depth=0,phase1=0; double ms=0;
};
struct Timer {
  std::chrono::steady_clock::time_point t=std::chrono::steady_clock::now();
  double ms()const{return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();}
};
struct Limit{};
}
