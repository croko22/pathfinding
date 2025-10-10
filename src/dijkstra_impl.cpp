#include "../include/pathfinding/dijkstra.hpp"
#include "../include/components/grid.hpp"
#include <queue>
#include <vector>
#include <limits>
#include <cmath>

using namespace std;

// Implementación de Dijkstra para grid 2D
vector<pair<int, int>> dijkstraGrid(Grid* grid) {
    int rows = grid->rows;
    int cols = grid->cols;
    auto start = grid->start;
    auto goal = grid->goal;
    
    // Verificar si start o goal están en obstáculos
    if (grid->grid[start.first][start.second] == 1 || 
        grid->grid[goal.first][goal.second] == 1) {
        return {};
    }
    
    // Matrices de distancia y predecesores
    vector<vector<double>> dist(rows, vector<double>(cols, numeric_limits<double>::max()));
    vector<vector<pair<int, int>>> prev(rows, vector<pair<int, int>>(cols, {-1, -1}));
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    
    // Direcciones: arriba, derecha, abajo, izquierda
    vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    // Cola de prioridad: (distancia, (x, y))
    priority_queue<pair<double, pair<int, int>>, 
                   vector<pair<double, pair<int, int>>>,
                   greater<pair<double, pair<int, int>>>> pq;
    
    dist[start.first][start.second] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [current_dist, current] = pq.top();
        pq.pop();
        
        int x = current.first;
        int y = current.second;
        
        if (visited[x][y]) continue;
        visited[x][y] = true;
        
        // Si llegamos al objetivo
        if (x == goal.first && y == goal.second) {
            break;
        }
        
        // Explorar vecinos
        for (auto [dx, dy] : directions) {
            int nx = x + dx;
            int ny = y + dy;
            
            // Verificar límites y obstáculos
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && 
                grid->grid[nx][ny] == 0) {
                
                double new_dist = current_dist + 1.0; // Costo uniforme
                
                if (new_dist < dist[nx][ny]) {
                    dist[nx][ny] = new_dist;
                    prev[nx][ny] = {x, y};
                    pq.push({new_dist, {nx, ny}});
                }
            }
        }
    }
    
    // Reconstruir camino
    vector<pair<int, int>> path;
    pair<int, int> current = goal;
    
    // Si no hay camino
    if (prev[goal.first][goal.second].first == -1) {
        return {};
    }
    
    while (current != start) {
        path.push_back(current);
        current = prev[current.first][current.second];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    
    return path;
}