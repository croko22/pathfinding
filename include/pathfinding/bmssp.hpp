#ifndef BMSSP_GRID_HPP
#define BMSSP_GRID_HPP

#include <vector>
#include <map>
#include <set>
#include <queue>
#include <limits>
#include <cmath>
#include <utility>
#include <algorithm>
#include <iostream>
#include "../components/grid.hpp"

using Cell = std::pair<int,int>;
using Weight = double;
using CellSet = std::set<Cell>;

static inline double manhattan(const Cell& a, const Cell& b){
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}

class BMSSPSolverGrid {
public:
    explicit BMSSPSolverGrid(Grid& g, bool allow_diagonals=false)
    : grid(g), diagonals(allow_diagonals)
    {
        INF = std::numeric_limits<double>::infinity();
        for(int i=0;i<grid.rows;++i){
            for(int j=0;j<grid.cols;++j){
                estimated_distances[{i,j}] = INF;
            }
        }
    }

    std::pair<CellSet, CellSet> BMSSP(int l, const CellSet& B, const CellSet& S){
        if(l==0) return base_case(B, S);
        auto [P, W] = find_pivots(B, S);
        DataStructureD D(*this);
        int M = static_cast<int>(std::pow(2.0, (l-1) * t_constant));
        D.initialize(M, B);
        for(const auto& x : P) D.insert(x, estimated_distances[x]);
        CellSet B0_prime = P.empty()? B : CellSet{};
        CellSet U;
        std::size_t limit = k_constant * static_cast<std::size_t>(std::pow(2.0, l));
        while(U.size() < limit && !D.is_empty()){
            auto [Bi, Si] = D.pull();
            auto [Bi_prime, Ui] = BMSSP(l-1, Bi, Si);
            U.insert(Ui.begin(), Ui.end());
            std::map<Cell, Weight> K;
            for(const auto& u : Ui){
                for(const auto& v : sucesores(u)){
                    double w = costo(u, v);
                    if(w>=INF) continue;
                    double new_dist = estimated_distances[u] + w;
                    if(new_dist < estimated_distances[v]){
                        estimated_distances[v] = new_dist;
                        if(B.count(v)) D.insert(v, new_dist);
                        else if(Bi.count(v)) K[v] = new_dist;
                    }
                }
            }
            for(const auto& x : Si){
                if(!Bi_prime.count(x)) K[x] = estimated_distances[x];
            }
            D.batch_prepend(K);
        }
        CellSet B_prime_final;
        CellSet final_U = U;
        return {B_prime_final, final_U};
    }

    void initialize_sources(const CellSet& B){
        for(auto& kv : estimated_distances) kv.second = INF;
        for(const auto& s : B){
            if(isFree(s)) estimated_distances[s] = 0.0;
        }
    }

    std::pair<std::map<Cell,Weight>, CellSet> run(int l, const CellSet& B, const CellSet& S){
        initialize_sources(B);
        auto [Bprime, U] = BMSSP(l, B, S);
        std::map<Cell,Weight> answer;
        for(const auto& s : S) answer[s] = estimated_distances[s];
        return {answer, U};
    }

    std::vector<Cell> sucesores(const Cell& u) const {
        static const std::vector<Cell> moves4 = {{1,0},{-1,0},{0,1},{0,-1}};
        static const std::vector<Cell> moves8 = {
            {1,0},{-1,0},{0,1},{0,-1},
            {1,1},{1,-1},{-1,1},{-1,-1}
        };
        const auto& moves = diagonals ? moves8 : moves4;
        std::vector<Cell> res;
        for(const auto& d : moves){
            int nx = u.first + d.first;
            int ny = u.second + d.second;
            if(inBounds(nx,ny) && isFree({nx,ny})) res.push_back({nx,ny});
        }
        return res;
    }

    std::vector<Cell> vecinosDe(const Cell& u) const {
        static const std::vector<Cell> moves4 = {{1,0},{-1,0},{0,1},{0,-1}};
        static const std::vector<Cell> moves8 = {
            {1,0},{-1,0},{0,1},{0,-1},
            {1,1},{1,-1},{-1,1},{-1,-1}
        };
        const auto& moves = diagonals ? moves8 : moves4;
        std::vector<Cell> res;
        for(const auto& d : moves){
            int nx = u.first + d.first;
            int ny = u.second + d.second;
            if(inBounds(nx,ny)) res.push_back({nx,ny});
        }
        return res;
    }

private:
    static constexpr int k_constant = 1;
    static constexpr int t_constant = 1;
    Grid& grid;
    bool diagonals;
    double INF;
    std::map<Cell, Weight> estimated_distances;

    inline bool inBounds(int x, int y) const {
        return (x>=0 && x<grid.rows && y>=0 && y<grid.cols);
    }

    inline bool isFree(const Cell& c) const {
        return inBounds(c.first, c.second) && grid.grid[c.first][c.second]==0;
    }

    inline double costo(const Cell& a, const Cell& b) const {
        if(!isFree(a) || !isFree(b)) return INF;
        int dx = std::abs(a.first - b.first);
        int dy = std::abs(a.second - b.second);
        if(dx+dy==1) return 1.0;
        if(dx==1 && dy==1) return diagonals ? std::sqrt(2.0) : INF;
        return INF;
    }

    std::pair<CellSet, CellSet> base_case(const CellSet& B, const CellSet& S){
        struct QItem {
            Cell c;
            Weight d;
            bool operator>(const QItem& o) const { return d > o.d; }
        };
        std::priority_queue<QItem, std::vector<QItem>, std::greater<QItem>> pq;
        for(const auto& s : B){
            if(isFree(s) && estimated_distances[s] > 0.0) estimated_distances[s] = 0.0;
        }
        for(const auto& s : B){
            if(isFree(s)) pq.push({s, estimated_distances[s]});
        }
        CellSet visited;
        auto reached_all = [&](){
            for(const auto& t : S){
                if(estimated_distances[t] == INF) return false;
            }
            return true;
        };
        while(!pq.empty()){
            auto [u, du] = pq.top(); pq.pop();
            if(du != estimated_distances[u]) continue;
            visited.insert(u);
            if(S.count(u) && reached_all()) break;
            for(const auto& v : sucesores(u)){
                double w = costo(u, v);
                if(w>=INF) continue;
                double nd = du + w;
                if(nd < estimated_distances[v]){
                    estimated_distances[v] = nd;
                    pq.push({v, nd});
                }
            }
        }
        return {CellSet{}, visited};
    }

    std::pair<CellSet, CellSet> find_pivots(const CellSet& B, const CellSet& S){
        return {B, S};
    }

    class DataStructureD {
    public:
        struct RecursiveTask { CellSet B; CellSet S; };
        explicit DataStructureD(BMSSPSolverGrid& owner) : owner(owner) {}
        void initialize(int, const CellSet& B){ tasks.push_back({B, CellSet{}}); }
        void insert(const Cell& v, Weight){ 
            CellSet Bv = {v};
            CellSet Sv;
            for(const auto& n : owner.vecinosDe(v)){
                if(owner.isFree(n)) Sv.insert(n);
            }
            tasks.push_back({Bv, Sv});
        }
        void batch_prepend(const std::map<Cell, Weight>& items){
            if(items.empty()) return;
            CellSet Sv;
            for(const auto& kv : items) Sv.insert(kv.first);
            tasks.push_front({CellSet{}, Sv});
        }
        bool is_empty() const { return tasks.empty(); }
        RecursiveTask pull(){
            if(tasks.empty()) return {};
            auto t = tasks.front();
            tasks.pop_front();
            return t;
        }
    private:
        BMSSPSolverGrid& owner;
        std::deque<RecursiveTask> tasks;
    };
};

#endif
