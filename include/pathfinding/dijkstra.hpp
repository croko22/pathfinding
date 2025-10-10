#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include "../components/grid.hpp"
#include <queue>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct DijkstraNode
{
    int x, y;
    double cost;
    DijkstraNode *parent;

    DijkstraNode(int x, int y, double cost = 0, DijkstraNode *parent = nullptr)
        : x(x), y(y), cost(cost), parent(parent) {}

    bool operator==(const DijkstraNode &other) const
    {
        return x == other.x && y == other.y;
    }
};

struct DijkstraCompare
{
    bool operator()(const DijkstraNode *a, const DijkstraNode *b) const
    {
        return a->cost > b->cost;
    }
};

class Dijkstra
{
private:
    Grid *grid;

    const vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

    bool isValid(int x, int y)
    {
        return x >= 0 && x < grid->rows && y >= 0 && y < grid->cols;
    }

    bool isTraversable(int x, int y)
    {
        return isValid(x, y) && grid->grid[x][y] == 0;
    }

    vector<pair<int, int>> reconstructPath(DijkstraNode *goalNode)
    {
        vector<pair<int, int>> path;
        DijkstraNode *current = goalNode;
        while (current != nullptr)
        {
            path.push_back({current->x, current->y});
            current = current->parent;
        }
        reverse(path.begin(), path.end());
        return path;
    }

    void cleanup(unordered_map<int, unordered_map<int, DijkstraNode *>> &allNodes)
    {
        for (auto &row : allNodes)
        {
            for (auto &nodePair : row.second)
            {
                delete nodePair.second;
            }
        }
    }

public:
    Dijkstra(Grid *g) : grid(g) {}

    vector<pair<int, int>> findPath()
    {
        auto [startX, startY] = grid->start;
        auto [goalX, goalY] = grid->goal;

        if (!isTraversable(startX, startY) || !isTraversable(goalX, goalY))
        {
            return {};
        }

        priority_queue<DijkstraNode *, vector<DijkstraNode *>, DijkstraCompare> openList;
        unordered_map<int, unordered_map<int, bool>> closedList;
        unordered_map<int, unordered_map<int, DijkstraNode *>> allNodes;

        DijkstraNode *startNode = new DijkstraNode(startX, startY, 0);
        openList.push(startNode);
        allNodes[startX][startY] = startNode;

        while (!openList.empty())
        {
            DijkstraNode *current = openList.top();
            openList.pop();

            int currX = current->x;
            int currY = current->y;

            if (closedList[currX][currY])
            {
                continue;
            }

            closedList[currX][currY] = true;

            if (currX == goalX && currY == goalY)
            {
                vector<pair<int, int>> path = reconstructPath(current);
                cleanup(allNodes);
                return path;
            }

            for (auto [dx, dy] : directions)
            {
                int newX = currX + dx;
                int newY = currY + dy;

                if (!isTraversable(newX, newY) || closedList[newX][newY])
                {
                    continue;
                }

                double moveCost = (dx == 0 || dy == 0) ? 1.0 : 1.414;
                double newCost = current->cost + moveCost;

                if (allNodes.count(newX) && allNodes[newX].count(newY))
                {
                    DijkstraNode *existingNode = allNodes[newX][newY];
                    if (newCost < existingNode->cost)
                    {
                        existingNode->cost = newCost;
                        existingNode->parent = current;
                        openList.push(existingNode);
                    }
                }
                else
                {
                    DijkstraNode *newNode = new DijkstraNode(newX, newY, newCost, current);
                    openList.push(newNode);
                    allNodes[newX][newY] = newNode;
                }
            }
        }

        cleanup(allNodes);
        return {};
    }

    /**
     * @brief Calcula el costo total de un camino dado.
     * El costo es 1.0 para movimientos horizontales/verticales y 1.414 para diagonales.
     * @param path El camino como un vector de coordenadas.
     * @return El costo total como un double.
     */
    double calculatePathCost(const vector<pair<int, int>> &path)
    {
        if (path.size() < 2)
            return 0.0;

        double totalCost = 0.0;
        for (size_t i = 1; i < path.size(); i++)
        {
            int dx = path[i].first - path[i - 1].first;
            int dy = path[i].second - path[i - 1].second;

            if (dx == 0 || dy == 0)
            {
                totalCost += 1.0;
            }
            else
            {
                totalCost += 1.414;
            }
        }
        return totalCost;
    }
};

#endif // DIJKSTRA_HPP