#include <iostream>
#include <vector>
#include <chrono>
#include "a_star.hpp" // Include your A* header

int main()
{
    const int GRID_SIZE = 1000;
    const int N_NODES = GRID_SIZE * GRID_SIZE;

    std::cout << "Construyendo mapa de " << N_NODES << " nodos (" << GRID_SIZE << "x" << GRID_SIZE << ")..." << std::endl;

    auto t_start_build = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<int>> grid(GRID_SIZE, std::vector<int>(GRID_SIZE, 0));

    int wall_x = GRID_SIZE / 2;
    for (int y = 100; y < GRID_SIZE - 100; ++y)
    {
        grid[y][wall_x] = 1;
    }

    auto t_end_build = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> build_time = t_end_build - t_start_build;
    std::cout << "Mapa construido en " << build_time.count() << " segundos." << std::endl;

    Point start = {0, 0};
    Point goal = {GRID_SIZE - 1, GRID_SIZE - 1};

    std::cout << "\nEjecutando el algoritmo A*..." << std::endl;
    auto t_start_astar = std::chrono::high_resolution_clock::now();

    std::vector<Point> path = a_star(grid, start, goal);

    auto t_end_astar = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> astar_time = t_end_astar - t_start_astar;

    std::cout << "A* finalizado en " << astar_time.count() << " segundos." << std::endl;

    std::cout << "\n--- Resultados de ejemplo ---" << std::endl;
    if (path.empty())
    {
        std::cout << "No se encontro un camino." << std::endl;
    }
    else
    {
        std::cout << "Se encontro un camino con " << path.size() << " pasos." << std::endl;
    }

    return 0;
}