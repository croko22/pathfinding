#ifndef A_STAR_HPP
#define A_STAR_HPP

#include <vector>

// Declare the Point structure for coordinates
struct Point
{
    int x, y;
    bool operator==(const Point &other) const;
};

// Function declaration for the A* algorithm
std::vector<Point> a_star(const std::vector<std::vector<int>> &grid, Point start, Point goal);

#endif // A_STAR_HPP