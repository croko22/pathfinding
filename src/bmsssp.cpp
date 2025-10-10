#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <limits>
#include <cmath>
#include <chrono>
#include <cstdlib>

using Vertex = int;
using Weight = double;
using VertexSet = std::set<Vertex>;

struct Edge
{
    Vertex to;
    Weight weight;
};

using Graph = std::map<Vertex, std::vector<Edge>>;

const int k_constant = 1;
const int t_constant = 1;

class DataStructureD
{
public:
    struct RecursiveTask
    {
        VertexSet B;
        VertexSet S;
    };

    void insert(Vertex /*v*/, Weight /*estimated_dist*/) {}
    RecursiveTask pull() { return RecursiveTask{}; }
    void batch_prepend(const std::map<Vertex, Weight> & /*items*/) {}
    bool is_empty() const { return true; }
    void initialize(int /*M*/, const VertexSet & /*B*/) {}
};

class BMSSPSolver
{
public:
    BMSSPSolver(const Graph &graph) : g(graph) {}

    std::pair<VertexSet, VertexSet> BMSSP(int l, const VertexSet &B, const VertexSet &S)
    {
        if (l == 0)
            return base_case(B, S);

        auto [P, W] = find_pivots(B, S);

        DataStructureD D;
        int M = static_cast<int>(std::pow(2, (l - 1) * t_constant));
        D.initialize(M, B);

        for (Vertex x : P)
            D.insert(x, estimated_distances[x]);

        VertexSet B0_prime = P.empty() ? B : VertexSet();
        VertexSet U;

        size_t limit = k_constant * static_cast<size_t>(std::pow(2, l));
        while (U.size() < limit && !D.is_empty())
        {
            auto [Bi, Si] = D.pull();
            auto [Bi_prime, Ui] = BMSSP(l - 1, Bi, Si);
            U.insert(Ui.begin(), Ui.end());

            std::map<Vertex, Weight> K;

            for (Vertex u : Ui)
            {
                if (g.count(u))
                {
                    for (const auto &edge : g.at(u))
                    {
                        Vertex v = edge.to;
                        Weight new_dist = estimated_distances[u] + edge.weight;

                        if (new_dist < estimated_distances[v])
                        {
                            estimated_distances[v] = new_dist;

                            if (B.count(v))
                                D.insert(v, new_dist);
                            else if (Bi.count(v))
                                K[v] = new_dist;
                        }
                    }
                }
            }

            for (Vertex x : Si)
            {
                if (!Bi_prime.count(x))
                    K[x] = estimated_distances[x];
            }
            D.batch_prepend(K);
        }

        VertexSet B_prime_final;
        VertexSet final_U = U;
        return {B_prime_final, final_U};
    }

private:
    Graph g;
    std::map<Vertex, Weight> estimated_distances;

    std::pair<VertexSet, VertexSet> base_case(const VertexSet & /*B*/, const VertexSet & /*S*/)
    {
        return {VertexSet(), VertexSet()};
    }

    std::pair<VertexSet, VertexSet> find_pivots(const VertexSet & /*B*/, const VertexSet & /*S*/)
    {
        return {VertexSet(), VertexSet()};
    }
};

// int main(int argc, char **argv)
// {

//     const int default_nodes = 1000000;
//     int n_nodes = default_nodes;
//     if (argc > 1)
//     {
//         try
//         {
//             n_nodes = std::max(1, std::stoi(argv[1]));
//         }
//         catch (...)
//         {
//             n_nodes = default_nodes;
//         }
//     }

//     std::cout << "Building graph with " << n_nodes << " nodes...\n";
//     Graph my_graph;

//     auto t0 = std::chrono::high_resolution_clock::now();

//     for (int i = 0; i < n_nodes; ++i)
//     {
//         if (i + 1 < n_nodes)
//             my_graph[i] = {{i + 1, 1.0}};
//         else
//             my_graph[i] = {};
//     }

//     auto t1 = std::chrono::high_resolution_clock::now();
//     std::chrono::duration<double> build_sec = t1 - t0;
//     std::cout << "Graph built in " << build_sec.count() << " s\n";

//     BMSSPSolver solver(my_graph);

//     int l = 2;
//     VertexSet initial_B;
//     if (n_nodes >= 2)
//     {
//         initial_B.insert(n_nodes - 2);
//         initial_B.insert(n_nodes - 1);
//     }
//     VertexSet initial_S = {0};

//     std::cout << "Running BMSSP (measuring only the BMSSP call)...\n";
//     auto t2 = std::chrono::high_resolution_clock::now();
//     auto [final_B, final_U] = solver.BMSSP(l, initial_B, initial_S);
//     auto t3 = std::chrono::high_resolution_clock::now();

//     std::chrono::duration<double> bmssp_sec = t3 - t2;
//     std::cout << "BMSSP call finished in " << bmssp_sec.count() << " s\n";

//     std::cout << "Visited vertices (U) size: " << final_U.size() << "\n";

//     return 0;
// }