#pragma once
#include <random>
#include <vector>
#include "strategy/IStrategy.hpp"


class HuntStrat : public IStrategy {
private:
    bool diag_;
    mutable std::mt19937 rng_;

    bool is_inside(const BoardSnapshot& view, Point p) const;
    std::vector<Point> get_adj(Point p) const;
    std::vector<Point> find_wounded(const BoardSnapshot& view) const;

public:
    explicit HuntStrat(bool diag = false);
    Point next_shot(const BoardSnapshot& view) override;
};
