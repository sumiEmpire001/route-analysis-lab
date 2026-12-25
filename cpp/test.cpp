#include "route_graph.hpp"
#include <cassert>
#include <limits>
#include <stdexcept>
int main(){
 using namespace route_lab;
 std::vector<Edge> e={{"A","B",2},{"B","C",3},{"A","C",9}};
 Result r=shortest_path(e,"A","C"); assert(r.reachable&&r.cost==5&&r.path.size()==3);
 assert(shortest_path(e,"A","A").cost==0);
 assert(!shortest_path(e,"C","A").reachable);
 bool bad=false; try{shortest_path({{"A","B",-1}},"A","B");}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{shortest_path({{"A","B",std::numeric_limits<double>::infinity()}},"A","B");}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{shortest_path(e,"Z","A");}catch(const std::invalid_argument&){bad=true;} assert(bad);
}
