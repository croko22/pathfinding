#include "include/components/grid.hpp"
#include <bits/stdc++.h>

using namespace std;



class D_star {
private:
    Grid& grid;
    const double INF = 1e9;
    map<pair<int,int>, Nodo> nodos;
    set<Nodo*, Comparar> U;

public:
    D_star(Grid& g) : grid(g) {}

    double heuristica(pair<int,int> a, pair<int,int> b) {
        return abs(a.first - b.first) + abs(a.second - b.second);
    }

    vector<pair<int,int>> sucesores(pair<int,int> u) {
        vector<pair<int,int>> moves = {{1,0},{-1,0},{0,1},{0,-1}};
        vector<pair<int,int>> res;
        for (auto d : moves) {
            int nx = u.first + d.first;
            int ny = u.second + d.second;
            if (nx >= 0 && nx < grid.rows && ny >= 0 && ny < grid.cols && grid.grid[nx][ny] == 0) {
                res.push_back({nx, ny});
            }
        }
        return res;
    }

    vector<pair<int,int>> vecinosDe(pair<int,int> u) {
        vector<pair<int,int>> moves = {{1,0},{-1,0},{0,1},{0,-1},
                                      {1,1},{1,-1},{-1,1},{-1,-1}};
        vector<pair<int,int>> res;
        for (auto d : moves) {
            int nx = u.first + d.first;
            int ny = u.second + d.second;
            if (nx >= 0 && nx < grid.rows && ny >= 0 && ny < grid.cols) {
                res.push_back({nx, ny});
            }
        }
        return res;
    }

    pair<double, double> calcularKey(pair<int,int> s) {
        Nodo &n = nodos[s];
        double val = min(n.g, n.rhs);
        return { val + heuristica(grid.start, s) + grid.km, val };
    }

    void insertar(pair<int,int> s) {
        Nodo &n = nodos[s];
        U.erase(&n); // Eliminar si ya está en U
        n.key = calcularKey(s);
        U.insert(&n);
    }

    void actualizarVertice(pair<int,int> u) {
        if (u != grid.goal) {
            double minimo = INF;
            for (auto s : sucesores(u)) {
                minimo = min(minimo, 1.0 + nodos[s].g);
            }
            nodos[u].rhs = minimo;
        }
        
        // Si g != rhs, debe estar en U
        if (nodos[u].g != nodos[u].rhs) {
            insertar(u);
        } else {
            U.erase(&nodos[u]);
        }
    }

    void computeShortestPath() {
        while (!U.empty() && 
              ((*U.begin())->key < calcularKey(grid.start) || 
               nodos[grid.start].rhs != nodos[grid.start].g)) {
            
            Nodo* u = *U.begin();
            U.erase(U.begin());

            if (u->g > u->rhs) {
                // Overconsistent: actualizar g
                u->g = u->rhs;
                for (auto p : sucesores({u->x, u->y})) {
                    actualizarVertice(p);
                }
            } else {
                // Underconsistent: marcar como INF y reexpandir
                u->g = INF;
                for (auto p : sucesores({u->x, u->y})) {
                    actualizarVertice(p);
                }
                actualizarVertice({u->x, u->y});
            }
        }
    }

    void inicializar() {
        nodos.clear();
        U.clear();
        
        for (int i = 0; i < grid.rows; i++) {
            for (int j = 0; j < grid.cols; j++) {
                Nodo n;
                n.x = i; 
                n.y = j;
                n.g = INF;
                n.rhs = INF;
                nodos[{i, j}] = n;
            }
        }
        nodos[grid.goal].rhs = 0;
        insertar(grid.goal);
        computeShortestPath();
    }

    void onObstacleAdded(int x, int y) {
        grid.km += heuristica(grid.start, {x, y});
        
        for (auto v : vecinosDe({x, y})) {
            actualizarVertice(v);
        }
        
        computeShortestPath();
    }

    vector<pair<int, int>> encontrarCamino() {
        vector<pair<int, int>> camino;
        pair<int, int> actual = grid.start;
        
        while (actual != grid.goal) {
            if (nodos[actual].g == INF) {
                return {}; // No hay camino
            }
            
            camino.push_back(actual);
            
            pair<int, int> siguiente;
            double mejor = INF;
            for (auto s : sucesores(actual)) {
                double val = 1.0 + nodos[s].g;
                if (val < mejor) {
                    mejor = val;
                    siguiente = s;
                }
            }
            actual = siguiente;
        }
        camino.push_back(grid.goal);
        return camino;
    }

    void iniciarDStar() {
        cout << "Iniciando D*-Lite...\n";
        cout << "Inicio: (" << grid.start.first << "," << grid.start.second << ")\n";
        cout << "Meta: (" << grid.goal.first << "," << grid.goal.second << ")\n";
        
        inicializar();
        
        auto camino = encontrarCamino();
        if (camino.empty()) {
            cout << "No existe camino!\n";
            return;
        }
        
        cout << "Camino encontrado:\n";
        for (size_t i = 0; i < camino.size(); i++) {
            cout << "(" << camino[i].first << "," << camino[i].second << ")";
            if (i < camino.size() - 1) cout << " -> ";
        }
        cout << "\n";
    }

    // Método para simular navegación con obstáculos dinámicos
    void simularNavegacion() {
        cout << "Simulando navegación con D*-Lite...\n";
        inicializar();
        
        pair<int, int> actual = grid.start;
        pair<int, int> anterior = grid.start;
        
        while (actual != grid.goal) {
            if (nodos[actual].g == INF) {
                cout << "No existe camino!\n";
                return;
            }
            
            // Encontrar siguiente movimiento
            pair<int, int> siguiente;
            double mejor = INF;
            for (auto s : sucesores(actual)) {
                double val = 1.0 + nodos[s].g;
                if (val < mejor) {
                    mejor = val;
                    siguiente = s;
                }
            }
            
            cout << "Moverse a (" << siguiente.first << "," << siguiente.second << ")\n";
            anterior = actual;
            actual = siguiente;
            
            // Simular detección de obstáculo (opcional)
            if (actual == make_pair(3, 3)) {
                cout << ">>> Obstáculo detectado en (4,3)! Replanificando...\n";
                grid.addObstacle(4, 3);
                onObstacleAdded(4, 3);
            }
        }
        
        cout << "Meta alcanzada!\n";
    }
};

// Función principal de ejemplo
int main() {
    // Crear grid de 10x10
    Grid grid(10, 10, {0, 0}, {9, 9});
    
    // Agregar algunos obstáculos
    grid.addObstacle(1, 1);
    grid.addObstacle(1, 0);
    grid.addObstacle(0,1);
    grid.addObstacle(1, 2);

    grid.addObstacle(2, 0);
    grid.addObstacle(3, 3);
    
    // Crear y ejecutar D*
    D_star dstar(grid);
    dstar.iniciarDStar();
    
    // Simular navegación con obstáculos dinámicos
    // dstar.simularNavegacion();
    
    return 0;
}