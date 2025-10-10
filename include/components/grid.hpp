#ifndef GRID_HPP
#define GRID_HPP

#include "structures.hpp"
#include <bits/stdc++.h>
using namespace std;

class Grid {
public:
    int rows, cols;
    vector<vector<int>> grid;
    pair<int, int> start, goal;
    double km;

    Grid(int r, int c, pair<int, int> s, pair<int, int> g)
        : rows(r), cols(c), start(s), goal(g), km(0.0) {
        grid.resize(rows, vector<int>(cols, 0));
    }
    
    void setStart(pair<int, int> s) { start = s; }
    void setGoal(pair<int, int> g) { goal = g; }

    void randomizeStartGoal() {
        srand(time(0));
        do {
            start = {rand() % rows, rand() % cols};
            goal = {rand() % rows, rand() % cols};
        } while (start == goal || grid[start.first][start.second] == 1 || grid[goal.first][goal.second] == 1);
    }
    
    void randomize(double obstacle_prob) {
        randomizeStartGoal();
        srand(time(0));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (make_pair(i, j) != start && make_pair(i, j) != goal)
                    grid[i][j] = (rand() / (double)RAND_MAX < obstacle_prob) ? 1 : 0;
    }

    void generateJSON(const string& filename) {
        ofstream file(filename);
        file << "{\n";
        file << "  \"rows\": " << rows << ",\n";
        file << "  \"cols\": " << cols << ",\n";
        file << "  \"start\": [" << start.first << ", " << start.second << "],\n";
        file << "  \"goal\": [" << goal.first << ", " << goal.second << "],\n";
        file << "  \"obstacles\": [\n";
        
        bool first = true;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    if (!first) file << ",\n";
                    file << "    [" << i << ", " << j << "]";
                    first = false;
                }
            }
        }
        
        file << "\n  ]\n";
        file << "}\n";
        file.close();
    }
    
    void addObstacle(int x, int y) {
        if (x >= 0 && x < rows && y >= 0 && y < cols && make_pair(x, y) != start && make_pair(x, y) != goal) {
            grid[x][y] = 1;
        }
    }
    
    void removeObstacle(int x, int y) {
        if (x >= 0 && x < rows && y >= 0 && y < cols) {
            grid[x][y] = 0;
        }
    }
};

#endif // GRID_HPP
