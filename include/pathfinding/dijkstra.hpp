#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include <vector>
#include <utility>

using Edge = std::pair<int, double>;
using Graph = std::vector<std::vector<Edge>>;

void dijkstra(const Graph &graph, int start_node, std::vector<double> &distances);

#endif // DIJKSTRA_HPP