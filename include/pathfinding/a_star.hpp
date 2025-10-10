#ifndef ASTAR_HPP
#define ASTAR_HPP

#include "../components/grid.hpp"
#include <queue>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct AStarNode
{
    int x, y;
    double g, h, f;
    AStarNode *parent;

    AStarNode(int x, int y, double g = 0, double h = 0, AStarNode *parent = nullptr)
        : x(x), y(y), g(g), h(h), f(g + h), parent(parent) {}

    bool operator==(const AStarNode &other) const
    {
        return x == other.x && y == other.y;
    }
};

struct AStarCompare
{
    bool operator()(const AStarNode *a, const AStarNode *b) const
    {
        if (a->f != b->f)
            return a->f > b->f;
        return a->h > b->h;
    }
};

class AStar
{
private:
    Grid *grid;

    const vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

    double heuristic(int x1, int y1, int x2, int y2)
    {
        return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
    }

    double manhattan(int x1, int y1, int x2, int y2)
    {
        return abs(x1 - x2) + abs(y1 - y2);
    }

    bool isValid(int x, int y)
    {
        return x >= 0 && x < grid->rows && y >= 0 && y < grid->cols;
    }

    bool isTraversable(int x, int y)
    {
        return isValid(x, y) && grid->grid[x][y] == 0;
    }

public:
    AStar(Grid *g) : grid(g) {}

    vector<pair<int, int>> findPath()
    {
        auto [startX, startY] = grid->start;
        auto [goalX, goalY] = grid->goal;

        if (!isTraversable(startX, startY) || !isTraversable(goalX, goalY))
        {
            return {};
        }

        priority_queue<AStarNode *, vector<AStarNode *>, AStarCompare> openList;

        unordered_map<int, unordered_map<int, bool>> closedList;
        unordered_map<int, unordered_map<int, AStarNode *>> allNodes;

        double hStart = heuristic(startX, startY, goalX, goalY);
        AStarNode *startNode = new AStarNode(startX, startY, 0, hStart);
        openList.push(startNode);
        allNodes[startX][startY] = startNode;

        while (!openList.empty())
        {

            AStarNode *current = openList.top();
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
                return reconstructPath(current);
            }

            for (auto [dx, dy] : directions)
            {
                int newX = currX + dx;
                int newY = currY + dy;

                if (!isTraversable(newX, newY))
                {
                    continue;
                }

                if (closedList[newX][newY])
                {
                    continue;
                }

                double moveCost = (dx == 0 || dy == 0) ? 1.0 : 1.414;
                double newG = current->g + moveCost;
                double newH = heuristic(newX, newY, goalX, goalY);
                double newF = newG + newH;

                if (allNodes.find(newX) != allNodes.end() &&
                    allNodes[newX].find(newY) != allNodes[newX].end())
                {

                    AStarNode *existingNode = allNodes[newX][newY];

                    if (newG < existingNode->g)
                    {
                        existingNode->g = newG;
                        existingNode->f = newF;
                        existingNode->parent = current;

                        openList.push(existingNode);
                    }
                }
                else
                {

                    AStarNode *newNode = new AStarNode(newX, newY, newG, newH, current);
                    openList.push(newNode);
                    allNodes[newX][newY] = newNode;
                }
            }
        }

        cleanup(allNodes);
        return {};
    }

    vector<pair<int, int>> reconstructPath(AStarNode *goalNode)
    {
        vector<pair<int, int>> path;
        AStarNode *current = goalNode;

        while (current != nullptr)
        {
            path.push_back({current->x, current->y});
            current = current->parent;
        }

        reverse(path.begin(), path.end());

        cleanupAllNodes();
        return path;
    }

    void cleanupAllNodes()
    {
    }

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

private:
    void cleanup(unordered_map<int, unordered_map<int, AStarNode *>> &allNodes)
    {
        for (auto &row : allNodes)
        {
            for (auto &nodePair : row.second)
            {
                delete nodePair.second;
            }
        }
    }
};

#endif