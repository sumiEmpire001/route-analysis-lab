#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
namespace route_lab {
static const std::size_t kMaxEdges=100000, kMaxNodes=10000, kMaxNameLength=128;
struct Edge { std::string from, to; double cost; };
struct Result { bool reachable; double cost; std::vector<std::string> path; };
inline Result shortest_path(const std::vector<Edge>& edges,const std::string& start,const std::string& goal) {
 if(start.empty()||goal.empty()||start.size()>kMaxNameLength||goal.size()>kMaxNameLength) throw std::invalid_argument("start and goal must be bounded and nonempty");
 if(edges.size()>kMaxEdges) throw std::length_error("too many edges");
 typedef std::pair<double,std::string> Node;
 std::unordered_map<std::string,std::vector<std::pair<std::string,double>>> graph;
 for(const auto& e:edges) {
  if(e.from.empty()||e.to.empty()||e.from.size()>kMaxNameLength||e.to.size()>kMaxNameLength||!std::isfinite(e.cost)||e.cost<0) throw std::invalid_argument("invalid edge");
  if(graph.find(e.from)==graph.end()&&graph.size()>=kMaxNodes) throw std::length_error("too many graph nodes");
  graph[e.from].push_back({e.to,e.cost});
  if(graph.find(e.to)==graph.end()&&graph.size()>=kMaxNodes) throw std::length_error("too many graph nodes");
  graph[e.to];
 }
 if(!graph.count(start)||!graph.count(goal)) throw std::invalid_argument("unknown start or destination");
 std::unordered_map<std::string,double> dist;
 std::unordered_map<std::string,std::string> prev;
 for(const auto& item:graph) dist[item.first]=std::numeric_limits<double>::infinity();
 dist[start]=0;
 std::priority_queue<Node,std::vector<Node>,std::greater<Node>> q; q.push({0,start});
 while(!q.empty()) {
  Node n=q.top(); q.pop();
  if(n.first!=dist[n.second]) continue;
  if(n.second==goal) break;
  for(const auto& e:graph[n.second]) {
   const double candidate=n.first+e.second;
   if(!std::isfinite(candidate)) throw std::overflow_error("path cost overflow");
   if(candidate<dist[e.first]) { dist[e.first]=candidate; prev[e.first]=n.second; q.push({candidate,e.first}); }
  }
 }
 if(!std::isfinite(dist[goal])) return {false,0,{}};
 std::vector<std::string> path;
 for(std::string at=goal;;at=prev.at(at)) { path.push_back(at); if(at==start) break; }
 std::reverse(path.begin(),path.end()); return {true,dist[goal],path};
}
}