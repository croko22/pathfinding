#include "../include/pathfinding/a_star.hpp"
#include <iostream>
#include <chrono>

int main()
{
    using namespace std::chrono;

    pair<int, int> start = {0, 0};
    pair<int, int> goal = {19, 19};
    Grid grid(20, 20, start, goal);

    for (int i = 5; i < 15; i++)
        grid.addObstacle(i, 10);
    grid.addObstacle(10, 5);
    grid.addObstacle(10, 6);
    grid.addObstacle(10, 7);

    AStar astar(&grid);

    auto t1 = high_resolution_clock::now();
    vector<pair<int, int>> path = astar.findPath();
    auto t2 = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(t2 - t1).count();

    if (path.empty())
    {
        cout << "No path found!" << endl;
    }
    else
    {
        cout << "Path found (" << path.size() << " steps):" << endl;
        for (auto [x, y] : path)
            cout << "(" << x << ", " << y << ") ";
        cout << endl;

        double cost = astar.calculatePathCost(path);
        cout << "Total cost: " << cost << endl;
    }

    cout << "Execution time: " << duration << " microseconds" << endl;
    return 0;
}
