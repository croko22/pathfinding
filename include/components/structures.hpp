#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP

#include <utility>
#include <cmath>

using namespace std;

struct Nodo
{
    int x, y;
    double g, rhs;
    pair<double, double> key;

    bool operator==(const Nodo &other) const
    {
        return x == other.x && y == other.y;
    }
};

struct Comparar
{
    bool operator()(const Nodo *a, const Nodo *b) const
    {
        if (a->key.first != b->key.first)
            return a->key.first < b->key.first;
        if (a->key.second != b->key.second)
            return a->key.second < b->key.second;

        if (a->x != b->x)
            return a->x < b->x;
        return a->y < b->y;
    }
};

#endif
