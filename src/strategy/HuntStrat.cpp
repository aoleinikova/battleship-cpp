#include "strategy/HuntStrat.hpp"

HuntStrat::HuntStrat(bool diag)
    : diag_(diag), rng_(std::random_device{}()) {}

bool HuntStrat::is_inside(const BoardSnapshot& view, Point p) const {
    return p.x >= 0 && p.x < view.w && p.y >= 0 && p.y < view.h;
}

std::vector<Point> HuntStrat::get_adj(Point p) const {
    std::vector<Point> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    if (diag_) {
        dirs.push_back({1, 1});
        dirs.push_back({-1, -1});
        dirs.push_back({1, -1});
        dirs.push_back({-1, 1});
    }

    std::vector<Point> res;
    for (const auto& d : dirs) res.push_back(Point{p.x + d.x, p.y + d.y});
    return res;
}

std::vector<Point> HuntStrat::find_wounded(const BoardSnapshot& view) const {
    std::vector<Point> res;

    for (int y = 0; y < view.h; ++y) {
        for (int x = 0; x < view.w; ++x) {
            if (view.cells[y][x] != CellState::Hit) continue;

            Point p{x, y};
            for (const Point& n : get_adj(p)) {
                if (is_inside(view, n) && view.cells[n.y][n.x] == CellState::Empty) {
                    res.push_back(p);
                    break;
                }
            }
        }
    }
    return res;
}

Point HuntStrat::next_shot(const BoardSnapshot& view) {
    auto wounded = find_wounded(view);

    // режим добивания -- ищем соседние пустые клетки вокруг раненых палуб
    if (!wounded.empty()) {
        std::vector<Point> prio;
        std::vector<Point> fall;

        for (const Point& w : wounded) {
            for (const Point& n : get_adj(w)) {
                if (!is_inside(view, n) || view.cells[n.y][n.x] != CellState::Empty) continue;

                // если с обратной стороны уже есть попадание бьем строго по оси корабля
                Point opp{w.x - (n.x - w.x), w.y - (n.y - w.y)};
                if (is_inside(view, opp) && view.cells[opp.y][opp.x] == CellState::Hit) {
                    prio.push_back(n);
                }
                else {
                    fall.push_back(n);
                }
            }
        }

        const auto& pool = !prio.empty() ? prio : fall;
        if (!pool.empty()) {
            std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);
            return pool[dist(rng_)];
        }
    }

    // шахматный обстрел -- сокращает перебор в два раза для кораблей от 2 палуб
    std::vector<Point> parity;
    std::vector<Point> empty;

    for (int y = 0; y < view.h; ++y) {
        for (int x = 0; x < view.w; ++x) {
            if (view.cells[y][x] == CellState::Empty) {
                empty.push_back(Point{x, y});
                if ((x + y) % 2 == 0) parity.push_back(Point{x, y});
            }
        }
    }

    const auto& hunt = !parity.empty() ? parity : empty;
    if (hunt.empty()) return Point{0, 0};

    std::uniform_int_distribution<size_t> dist(0, hunt.size() - 1);
    return hunt[dist(rng_)];
}
