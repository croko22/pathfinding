#include "../include/pathfinding/dijkstra.hpp"
#include <queue>
#include <limits>

void dijkstra(const Graph &graph, int start_node, std::vector<double> &distances)
{
    distances.assign(graph.size(), std::numeric_limits<double>::infinity());
    distances[start_node] = 0.0;

    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;
    pq.push({0.0, start_node});

    while (!pq.empty())
    {
        double current_dist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (current_dist > distances[u])
        {
            continue;
        }

        for (const auto &edge : graph[u])
        {
            int v = edge.first;
            double weight = edge.second;

            if (distances[u] + weight < distances[v])
            {
                distances[v] = distances[u] + weight;
                pq.push({distances[v], v});
            }
        }
    }
}