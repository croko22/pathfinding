#include "../include/pathfinding/a_star.hpp"
#include <iostream>

int main() {
    // Crear grid de 10x10
    pair<int, int> start = {0, 0};
    pair<int, int> goal = {9, 9};
    Grid grid(10, 10, start, goal);
    
    // Agregar algunos obstáculos
    grid.addObstacle(1, 1);
    grid.addObstacle(1, 2);
    grid.addObstacle(2, 1);
    grid.addObstacle(5, 5);
    grid.addObstacle(5, 6);
    grid.addObstacle(6, 5);
    
    // Crear buscador A*
    AStar astar(&grid);
    
    // Encontrar camino
    vector<pair<int, int>> path = astar.findPath();
    
    // Mostrar resultados
    if (path.empty()) {
        cout << "No se encontró camino!" << endl;
    } else {
        cout << "Camino encontrado (" << path.size() << " pasos):" << endl;
        for (auto [x, y] : path) {
            cout << "(" << x << ", " << y << ") ";
        }
        cout << endl;
        
        double cost = astar.calculatePathCost(path);
        cout << "Costo total: " << cost << endl;
    }
    
    return 0;
}