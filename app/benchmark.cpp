#include "../include/pathfinding/a_star.hpp"
#include "../include/pathfinding/d_star.hpp"
#include "../include/pathfinding/dijkstra.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

// Mide el tiempo de ejecución de una función lambda
static double measure_seconds(const std::function<void()> &fn)
{
    auto start = Clock::now();
    fn();
    auto end = Clock::now();
    std::chrono::duration<double> dur = end - start;
    return dur.count();
}

int main(int argc, char **argv)
{
    int reps = 5;
    int max_iter = 5;
    int base_rows = 1000;
    int base_cols = 1000;

    if (argc >= 2)
        reps = std::stoi(argv[1]);
    if (argc >= 3)
        max_iter = std::stoi(argv[2]);

    std::filesystem::path outdir("output");
    std::filesystem::create_directories(outdir);

    std::ofstream results_file(outdir / "benchmark_results.csv");
    if (!results_file.is_open())
    {
        std::cerr << "Error: No se pudo abrir el archivo de salida.\n";
        return 1;
    }

    // Cabecera del CSV actualizada para incluir los costos
    results_file << "rows,cols,cells,a_star_avg_s,a_star_avg_cost,dijkstra_avg_s,dijkstra_avg_cost,d_star_lite_avg_s\n";

    std::cout << "Ejecutando benchmark: " << max_iter << " iteraciones, " << reps << " repeticiones por iteración.\n";

    auto benchmark_start_time = Clock::now();

    std::cout << "Progreso: ";
    for (int i = 1; i <= max_iter; ++i)
    {
        int rows = base_rows;
        int cols = i * base_cols;

        Grid grid(rows, cols, {0, 0}, {rows - 1, cols - 1});
        grid.randomize(0.2);

        double a_star_total_time = 0.0;
        double a_star_total_cost = 0.0;
        double dijkstra_total_time = 0.0;
        double dijkstra_total_cost = 0.0;
        double d_star_total_time = 0.0;

        for (int j = 0; j < reps; ++j)
        {
            // Medición para A*
            AStar astar(&grid);
            std::vector<std::pair<int, int>> a_star_path;
            a_star_total_time += measure_seconds([&]()
                                                 { a_star_path = astar.findPath(); });
            a_star_total_cost += astar.calculatePathCost(a_star_path);

            // Medición para Dijkstra
            Dijkstra dijkstra(&grid);
            std::vector<std::pair<int, int>> dijkstra_path;
            dijkstra_total_time += measure_seconds([&]()
                                                   { dijkstra_path = dijkstra.findPath(); });
            dijkstra_total_cost += dijkstra.calculatePathCost(dijkstra_path);

            // Medición para D* Lite (solo tiempo)
            d_star_total_time += measure_seconds([&]()
                                                 {
                D_star dstar(grid);
                dstar.iniciarDStar();
                (void)dstar.encontrarCamino(); });

            grid.randomizeStartGoal();
        }

        // Cálculo de promedios
        double a_star_avg_s = a_star_total_time / static_cast<double>(reps);
        double a_star_avg_cost = a_star_total_cost / static_cast<double>(reps);
        double dijkstra_avg_s = dijkstra_total_time / static_cast<double>(reps);
        double dijkstra_avg_cost = dijkstra_total_cost / static_cast<double>(reps);
        double d_star_avg_s = d_star_total_time / static_cast<double>(reps);

        // Escritura de la fila en el CSV
        results_file << rows << "," << cols << "," << (long long)rows * cols << ","
                     << a_star_avg_s << "," << a_star_avg_cost << ","
                     << dijkstra_avg_s << "," << dijkstra_avg_cost << ","
                     << d_star_avg_s << "\n";

        std::cout << "." << std::flush;
    }

    auto benchmark_end_time = Clock::now();
    std::chrono::duration<double> total_duration = benchmark_end_time - benchmark_start_time;

    std::cout << "\nBenchmark completado. Resultados guardados en: " << (outdir / "benchmark_results.csv").string() << "\n";
    std::cout << "Tiempo total de ejecución del benchmark: " << total_duration.count() << " segundos.\n";

    return 0;
}