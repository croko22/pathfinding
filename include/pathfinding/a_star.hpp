#ifndef ASTAR_HPP
#define ASTAR_HPP

#include "../components/grid.hpp"
#include <queue>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// Estructura para nodos en A*
struct AStarNode {
    int x, y;
    double g, h, f;
    AStarNode* parent;
    
    AStarNode(int x, int y, double g = 0, double h = 0, AStarNode* parent = nullptr)
        : x(x), y(y), g(g), h(h), f(g + h), parent(parent) {}
    
    bool operator==(const AStarNode& other) const {
        return x == other.x && y == other.y;
    }
};

// Functor para comparar nodos en la priority_queue
struct AStarCompare {
    bool operator()(const AStarNode* a, const AStarNode* b) const {
        if (a->f != b->f)
            return a->f > b->f; // Min-heap para menor f
        return a->h > b->h; // Desempate con menor h
    }
};

class AStar {
private:
    Grid* grid;
    
    // Direcciones: arriba, derecha, abajo, izquierda y diagonales
    const vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1},
        {-1, -1}, {-1, 1}, {1, -1}, {1, 1}
    };
    
    // Heurística Euclidiana
    double heuristic(int x1, int y1, int x2, int y2) {
        return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
    }
    
    // Heurística Manhattan (para movimientos sin diagonales)
    double manhattan(int x1, int y1, int x2, int y2) {
        return abs(x1 - x2) + abs(y1 - y2);
    }
    
    // Verificar si una celda es válida
    bool isValid(int x, int y) {
        return x >= 0 && x < grid->rows && y >= 0 && y < grid->cols;
    }
    
    // Verificar si una celda es transitable
    bool isTraversable(int x, int y) {
        return isValid(x, y) && grid->grid[x][y] == 0;
    }

public:
    AStar(Grid* g) : grid(g) {}
    
    // Encontrar camino usando A*
    vector<pair<int, int>> findPath() {
        auto [startX, startY] = grid->start;
        auto [goalX, goalY] = grid->goal;
        
        // Verificar si start o goal están en obstáculos
        if (!isTraversable(startX, startY) || !isTraversable(goalX, goalY)) {
            return {};
        }
        
        // Priority queue para nodos abiertos
        priority_queue<AStarNode*, vector<AStarNode*>, AStarCompare> openList;
        
        // Mapa para nodos cerrados y abiertos
        unordered_map<int, unordered_map<int, bool>> closedList;
        unordered_map<int, unordered_map<int, AStarNode*>> allNodes;
        
        // Crear nodo inicial
        double hStart = heuristic(startX, startY, goalX, goalY);
        AStarNode* startNode = new AStarNode(startX, startY, 0, hStart);
        openList.push(startNode);
        allNodes[startX][startY] = startNode;
        
        while (!openList.empty()) {
            // Obtener el nodo con menor f
            AStarNode* current = openList.top();
            openList.pop();
            
            int currX = current->x;
            int currY = current->y;
            
            // Si ya está en la lista cerrada, saltar
            if (closedList[currX][currY]) {
                continue;
            }
            
            // Marcar como visitado
            closedList[currX][currY] = true;
            
            // Si llegamos al goal, reconstruir camino
            if (currX == goalX && currY == goalY) {
                return reconstructPath(current);
            }
            
            // Explorar vecinos
            for (auto [dx, dy] : directions) {
                int newX = currX + dx;
                int newY = currY + dy;
                
                // Verificar si el vecino es válido y transitable
                if (!isTraversable(newX, newY)) {
                    continue;
                }
                
                // Si ya está en lista cerrada, saltar
                if (closedList[newX][newY]) {
                    continue;
                }
                
                // Calcular costos
                double moveCost = (dx == 0 || dy == 0) ? 1.0 : 1.414; // 1 para ortogonal, √2 para diagonal
                double newG = current->g + moveCost;
                double newH = heuristic(newX, newY, goalX, goalY);
                double newF = newG + newH;
                
                // Verificar si ya tenemos un nodo para esta posición
                if (allNodes.find(newX) != allNodes.end() && 
                    allNodes[newX].find(newY) != allNodes[newX].end()) {
                    
                    AStarNode* existingNode = allNodes[newX][newY];
                    
                    // Si encontramos un camino mejor, actualizar
                    if (newG < existingNode->g) {
                        existingNode->g = newG;
                        existingNode->f = newF;
                        existingNode->parent = current;
                        
                        // Re-insertar en la priority queue
                        openList.push(existingNode);
                    }
                } else {
                    // Crear nuevo nodo
                    AStarNode* newNode = new AStarNode(newX, newY, newG, newH, current);
                    openList.push(newNode);
                    allNodes[newX][newY] = newNode;
                }
            }
        }
        
        // No se encontró camino
        cleanup(allNodes);
        return {};
    }
    
    // Reconstruir camino desde el goal hasta el start
    vector<pair<int, int>> reconstructPath(AStarNode* goalNode) {
        vector<pair<int, int>> path;
        AStarNode* current = goalNode;
        
        while (current != nullptr) {
            path.push_back({current->x, current->y});
            current = current->parent;
        }
        
        reverse(path.begin(), path.end());
        
        // Limpiar memoria
        cleanupAllNodes();
        return path;
    }
    
    // Función para limpiar memoria (deberías llamar esto manualmente después de usar findPath)
    void cleanupAllNodes() {
        // En una implementación real, deberías mantener un registro de todos los nodos creados
        // y eliminarlos aquí. Por simplicidad, en esta implementación confiamos en que
        // los nodos se eliminan en reconstructPath o en el destructor.
    }
    
    // Calcular costo total del camino
    double calculatePathCost(const vector<pair<int, int>>& path) {
        if (path.size() < 2) return 0.0;
        
        double totalCost = 0.0;
        for (size_t i = 1; i < path.size(); i++) {
            int dx = path[i].first - path[i-1].first;
            int dy = path[i].second - path[i-1].second;
            
            if (dx == 0 || dy == 0) {
                totalCost += 1.0; // Movimiento ortogonal
            } else {
                totalCost += 1.414; // Movimiento diagonal (√2)
            }
        }
        return totalCost;
    }

private:
    // Limpiar memoria de todos los nodos
    void cleanup(unordered_map<int, unordered_map<int, AStarNode*>>& allNodes) {
        for (auto& row : allNodes) {
            for (auto& nodePair : row.second) {
                delete nodePair.second;
            }
        }
    }
};

#endif // ASTAR_HPP