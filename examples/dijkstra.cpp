#include "../include/pathfinding/dijkstra.hpp" // Cambiado de a_star.hpp a dijkstra.hpp
#include <iostream>
#include <chrono>

int main()
{
    using namespace std;
    using namespace std::chrono;

    pair<int, int> start = {0, 0};
    pair<int, int> goal = {19, 19};
    Grid grid(20, 20, start, goal);

    // Añadiendo los mismos obstáculos para comparar
    for (int i = 5; i < 15; i++)
        grid.addObstacle(i, 10);
    grid.addObstacle(10, 5);
    grid.addObstacle(10, 6);
    grid.addObstacle(10, 7);

    // Instanciamos la clase Dijkstra en lugar de AStar
    Dijkstra dijkstra(&grid);

    auto t1 = high_resolution_clock::now();
    // Usamos la nueva instancia para encontrar el camino
    vector<pair<int, int>> path = dijkstra.findPath();
    auto t2 = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(t2 - t1).count();

    if (path.empty())
    {
        cout << "No se encontró un camino!" << endl;
    }
    else
    {
        cout << "Camino encontrado (" << path.size() << " pasos):" << endl;
        for (const auto &p : path)
            cout << "(" << p.first << ", " << p.second << ") ";
        cout << endl;

        // El método para calcular el costo sigue siendo el mismo
        double cost = dijkstra.calculatePathCost(path);
        cout << "Costo total del camino: " << cost << endl;
    }

    cout << "Tiempo de ejecución: " << duration << " microsegundos" << endl;
    return 0;
}