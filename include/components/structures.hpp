#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP

#include <utility>   // para std::pair
#include <cmath>     // opcional, si usas cálculos de distancia o similares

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
        if (a->key.first != b->key.first)
            return a->key.first < b->key.first;
        if (a->key.second != b->key.second)
            return a->key.second < b->key.second;
        // Desempate adicional para evitar confusión en estructuras ordenadas
        if (a->x != b->x)
            return a->x < b->x;
        return a->y < b->y;
    }
};

#endif // STRUCTURES_HPP
