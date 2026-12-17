#include "strategy/RandStrat.hpp"
#include <vector>


RandStrat::RandStrat() : rng_(std::random_device{}()) {}


Point RandStrat::next_shot(const BoardSnapshot& view) {
    std::vector<Point> avail;

    for (int y = 0; y < view.h; ++y) {
        for (int x = 0; x < view.w; ++x) {
            if (view.cells[y][x] == CellState::Empty) {
                avail.push_back(Point{x, y});
            }
        }
    }

    if (avail.empty()) return Point{0, 0};
    std::uniform_int_distribution<size_t> dist(0, avail.size() - 1);
    return avail[dist(rng_)];
}
