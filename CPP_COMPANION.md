# C++ companion

This C++11 library implements Dijkstra shortest paths for directed graphs with finite nonnegative double costs. It rejects invalid node names, negative/non-finite edge costs, unknown endpoints, and accumulated cost overflow.

Resource bounds: at most 100,000 edges, 10,000 distinct nodes, and 128 characters per node identifier. Unreachable goals return reachable=false and an empty path. The Python CLI remains the JSON adapter and retains its five-decimal output rounding; this core returns the unrounded double.

Host-only algorithm: no Arduino board dependency. It is not a road-routing or live-navigation system; edge costs and graph validity remain caller responsibilities.
