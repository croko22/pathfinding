#include <bits/stdc++.h>
using namespace std;

// -------------------------------
// Estructuras de datos
// -------------------------------
struct Nodo {
    int x, y;
    double g, rhs;
    pair<double, double> key;

    bool operator==(const Nodo& other) const {
        return x == other.x && y == other.y;
    }
};

struct Comparar {
    bool operator()(const Nodo* a, const Nodo* b) const {
        if (a->key != b->key) return a->key < b->key;
        // Desempate para evitar que set considere nodos iguales
        if (a->x != b->x) return a->x < b->x;
        return a->y < b->y;
    }
};

// -------------------------------
// Parámetros globales
// -------------------------------
const double INF = 1e9;
int filas = 10, cols = 10;
pair<int,int> start = {0, 0};
pair<int,int> goal  = {9, 9};
double km = 0.0;

// Grid con obstáculos (0 = libre, 1 = obstáculo)
vector<vector<int>> grid(10, vector<int>(10, 0));

// Mapa de nodos
map<pair<int,int>, Nodo> nodos;

// Cola de prioridad (usamos set para permitir actualizaciones)
set<Nodo*, Comparar> U;

// -------------------------------
// Funciones auxiliares
// -------------------------------
double heuristica(pair<int,int> a, pair<int,int> b) {
    // Distancia de Manhattan
    return abs(a.first - b.first) + abs(a.second - b.second);
}

vector<pair<int,int>> sucesores(pair<int,int> u) {
    vector<pair<int,int>> moves = {{1,0},{-1,0},{0,1},{0,-1}};
    vector<pair<int,int>> res;
    for (auto d : moves) {
        int nx = u.first + d.first;
        int ny = u.second + d.second;
        if (nx >= 0 && nx < filas && ny >= 0 && ny < cols && grid[nx][ny] == 0) {
            res.push_back({nx, ny});
        }
    }
    return res;
}

vector<pair<int,int>> vecinosDe(pair<int,int> u) {
    vector<pair<int,int>> moves = {{1,0},{-1,0},{0,1},{0,-1}};
    vector<pair<int,int>> res;
    for (auto d : moves) {
        int nx = u.first + d.first;
        int ny = u.second + d.second;
        if (nx >= 0 && nx < filas && ny >= 0 && ny < cols) {
            res.push_back({nx, ny});
        }
    }
    return res;
}

pair<double, double> calcularKey(pair<int,int> s) {
    Nodo &n = nodos[s];
    double val = min(n.g, n.rhs);
    return { val + heuristica(start, s) + km, val };
}

void insertar(pair<int,int> s) {
    Nodo &n = nodos[s];
    // Eliminar si ya está en U
    U.erase(&n);
    n.key = calcularKey(s);
    U.insert(&n);
}

void actualizarVertice(pair<int,int> u) {
    if (u != goal) {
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
        // Si ya no es inconsistente, asegurarse de que no esté en U
        U.erase(&nodos[u]);
    }
}

void computeShortestPath() {
    while (!U.empty() && 
          ( (*U.begin())->key < calcularKey(start) || nodos[start].rhs != nodos[start].g )) {
        
        Nodo *u = *U.begin();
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
            // También actualizar a sí mismo (por si sus sucesores cambiaron)
            actualizarVertice({u->x, u->y});
        }
    }
}

// -------------------------------
// Inicialización
// -------------------------------
void inicializar() {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            Nodo n;
            n.x = i; n.y = j;
            n.g = INF;
            n.rhs = INF;
            nodos[{i, j}] = n;
        }
    }
    nodos[goal].rhs = 0;
    insertar(goal);
    computeShortestPath();
}

// -------------------------------
// Ejemplo principal
// -------------------------------
int main() {
    cout << "Iniciando D*-Lite...\n";

    inicializar();

    pair<int,int> s_actual = start;
    pair<int,int> s_anterior = start;

    while (s_actual != goal) {
        if (nodos[s_actual].g == INF) {
            cout << "No existe camino!\n";
            return 0;
        }

        // Elegir sucesor con menor costo (1 + g(s))
        pair<int,int> siguiente;
        double mejor = INF;
        for (auto s : sucesores(s_actual)) {
            double val = 1.0 + nodos[s].g;
            if (val < mejor) {
                mejor = val;
                siguiente = s;
            }
        }

        cout << "Moverse a (" << siguiente.first << "," << siguiente.second << ")\n";
        s_anterior = s_actual;
        s_actual = siguiente;

        // Simular aparición de obstáculo al llegar a (3,3)
        if (s_actual == make_pair(3, 3)) {
            cout << ">>> Aparece obstáculo en (4,3)\n";
            grid[4][3] = 1; // Marcar como obstáculo

            // Actualizar km: distancia recorrida desde la última posición
            km += heuristica(s_anterior, s_actual);

            // Actualizar todos los vecinos del obstáculo
            for (auto v : vecinosDe({4, 3})) {
                actualizarVertice(v);
            }

            // Replanificar
            computeShortestPath();
        }
    }

    cout << "Meta alcanzada!\n";
    return 0;
}