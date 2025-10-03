#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <chrono>

using Edge = std::pair<int, double>;

using Graph = std::vector<std::vector<Edge>>;

/**
 * @brief Ejecuta el algoritmo de Dijkstra en un grafo.
 * * @param graph El grafo (lista de adyacencia).
 * @param start_node El nodo inicial desde donde calcular las distancias.
 * @param distances Vector donde se almacenarán las distancias más cortas.
 */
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

int main()
{
    const int N_NODES = 1000000;
    std::cout << "Construyendo grafo con " << N_NODES << " nodos..." << std::endl;

    Graph graph(N_NODES);

    auto t_start_build = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < N_NODES - 1; ++i)
    {
        graph[i].push_back({i + 1, 1.0});

        if (i < N_NODES - 10)
        {
            graph[i].push_back({i + 10, 10.5});
        }
    }

    auto t_end_build = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> build_time = t_end_build - t_start_build;
    std::cout << "Grafo construido en " << build_time.count() << " segundos." << std::endl;

    std::cout << "\nEjecutando el algoritmo de Dijkstra..." << std::endl;
    std::vector<double> distances;

    auto t_start_dijkstra = std::chrono::high_resolution_clock::now();
    dijkstra(graph, 0, distances);
    auto t_end_dijkstra = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> dijkstra_time = t_end_dijkstra - t_start_dijkstra;
    std::cout << "Dijkstra finalizado en " << dijkstra_time.count() << " segundos." << std::endl;

    std::cout << "\n--- Resultados de ejemplo ---" << std::endl;
    std::cout << "Distancia del nodo 0 al 100: " << distances[100] << std::endl;
    std::cout << "Distancia del nodo 0 al " << N_NODES - 1 << ": " << distances[N_NODES - 1] << std::endl;

    return 0;
}