#include "route_graph.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
#define CHECK(x) do { if(!(x)) { std::cerr << "CHECK failed: " #x << " at " << __LINE__ << "\n"; return 1; } } while(0)
int main(){
 using namespace route_lab;
 std::vector<Edge> e={{"A","B",2},{"B","C",3},{"A","C",9}};
 Result r=shortest_path(e,"A","C"); CHECK(r.reachable&&r.cost==5&&r.path.size()==3);
 CHECK(shortest_path(e,"A","A").cost==0);
 CHECK(!shortest_path(e,"C","A").reachable);
 bool bad=false; try{shortest_path({{"A","B",-1}},"A","B");}catch(const std::invalid_argument&){bad=true;} CHECK(bad);
 bad=false; try{shortest_path({{"A","B",std::numeric_limits<double>::infinity()}},"A","B");}catch(const std::invalid_argument&){bad=true;} CHECK(bad);
 bad=false; try{shortest_path(e,"Z","A");}catch(const std::invalid_argument&){bad=true;} CHECK(bad);
 bad=false; try{shortest_path({{"A","B",std::numeric_limits<double>::max()},{"B","C",std::numeric_limits<double>::max()}},"A","C");}catch(const std::overflow_error&){bad=true;} CHECK(bad);
 bad=false; try{shortest_path({{"A",std::string(129,'B'),1}},"A","B");}catch(const std::invalid_argument&){bad=true;} CHECK(bad);
}