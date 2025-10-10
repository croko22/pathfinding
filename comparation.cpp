#include "include/pathfinding/d_start.hpp"
#include "include/pathfinding/a_star.hpp"
#include <bits/stdc++.h>

using namespace std;

// Función principal de ejemplo
int main() {
    int reps = 5;
    int steps = 10;
    int max_iter = 5;

    ofstream a_file("a_star_times.txt");
    ofstream d_file("d_star_times.txt");
    
    for (int i = 1; i < max_iter + 1; i++){
        int rows = 1000;
        int cols = i * 1000;

        std::cout << "Iteración " << i << ": Grid de " << rows << "x" << cols << endl;
        
        Grid grid(rows, cols, {0, 0}, {9, 9});
        grid.randomize(0.2);

        double a_time = 0.0;
        double d_time = 0.0;
        
        for (int j = 0; j < reps; j++){
            std::cout << " Repetición " << j+1 << ":\n";
            // A*
            auto start_a = chrono::high_resolution_clock::now();
            AStar astar(&grid);
            auto path = astar.findPath();
            auto end_a = chrono::high_resolution_clock::now();
            chrono::duration<double> duration_a = end_a - start_a;
            a_time += duration_a.count(); 

            // D*-Lite
            D_star dstar(grid);
            auto start_d = chrono::high_resolution_clock::now();
            dstar.iniciarDStar();
            auto path_d = dstar.encontrarCamino();
            auto end_d = chrono::high_resolution_clock::now();
            chrono::duration<double> duration_d = end_d - start_d;
            d_time += duration_d.count();

            grid.randomizeStartGoal();

        }
        std::cout << "  Tiempo promedio A*: " << (a_time / reps) << " segundos\n";
        std::cout << "  Tiempo promedio D*-Lite: " << (d_time / reps) << " segundos\n";
        a_file << rows << " " << cols << " " << (a_time / reps) << "\n";
        d_file << rows << " " << cols << " " << (d_time / reps) << "\n";
    }
    return 0;
}