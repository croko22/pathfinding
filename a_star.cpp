#include "a_star.hpp" // Include your own header
#include <queue>
#include <cmath>
#include <algorithm>
#include <vector>

// Define the operator for Point comparison
bool Point::operator==(const Point &other) const
{
    return x == other.x && y == other.y;
}

// Node structure used internally by the algorithm
struct Node
{
    Point pos;
    double g_cost;
    double h_cost;
    Node *parent;

    double f_cost() const { return g_cost + h_cost; }

    Node(Point p, double g, double h, Node *prt)
        : pos(p), g_cost(g), h_cost(h), parent(prt) {}
};

// Comparator for the priority queue
struct CompareNode
{
    bool operator()(const Node *a, const Node *b) const
    {
        return a->f_cost() > b->f_cost();
    }
};

// Heuristic function (Manhattan distance)
double heuristic(Point a, Point b)
{
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// Definition of the A* algorithm
std::vector<Point> a_star(const std::vector<std::vector<int>> &grid, Point start, Point goal)
{
    const int ROWS = grid.size();
    if (ROWS == 0)
        return {};
    const int COLS = grid[0].size();

    std::priority_queue<Node *, std::vector<Node *>, CompareNode> open_set;
    std::vector<Node *> all_nodes;
    std::vector<std::vector<double>> g_cost_map(ROWS, std::vector<double>(COLS, -1.0));

    Node *start_node = new Node(start, 0, heuristic(start, goal), nullptr);
    open_set.push(start_node);
    all_nodes.push_back(start_node);
    g_cost_map[start.y][start.x] = 0;

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};
    std::vector<Point> path;

    while (!open_set.empty())
    {
        Node *current_node = open_set.top();
        open_set.pop();

        if (current_node->pos == goal)
        {
            Node *temp = current_node;
            while (temp != nullptr)
            {
                path.push_back(temp->pos);
                temp = temp->parent;
            }
            std::reverse(path.begin(), path.end());
            break;
        }

        for (int i = 0; i < 4; ++i)
        {
            Point neighbor_pos = {current_node->pos.x + dx[i], current_node->pos.y + dy[i]};
            if (neighbor_pos.x < 0 || neighbor_pos.x >= COLS || neighbor_pos.y < 0 || neighbor_pos.y >= ROWS || grid[neighbor_pos.y][neighbor_pos.x] == 1)
            {
                continue;
            }

            double tentative_g_cost = current_node->g_cost + 1.0;
            if (g_cost_map[neighbor_pos.y][neighbor_pos.x] == -1.0 || tentative_g_cost < g_cost_map[neighbor_pos.y][neighbor_pos.x])
            {
                g_cost_map[neighbor_pos.y][neighbor_pos.x] = tentative_g_cost;
                double h = heuristic(neighbor_pos, goal);
                Node *neighbor_node = new Node(neighbor_pos, tentative_g_cost, h, current_node);
                open_set.push(neighbor_node);
                all_nodes.push_back(neighbor_node);
            }
        }
    }

    for (Node *node : all_nodes)
    {
        delete node;
    }

    return path;
}