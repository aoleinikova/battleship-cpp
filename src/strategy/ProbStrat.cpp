#include "strategy/ProbStrat.hpp"
#include "model/Ship.hpp"

ProbStrat::ProbStrat(const FleetCfg& cfg, bool diag)
    : cfg_(cfg), diag_(diag), rng_(std::random_device{}()) {}

/* тепловая карта как в классических ботах -- примеряем все корабли во все клетки */
Point ProbStrat::next_shot(const BoardSnapshot& view) {
    using IntGrid = std::vector<std::vector<int>>;
    using BoolGrid = std::vector<std::vector<bool>>;

    int w = view.w;
    int h = view.h;
    IntGrid heat(h, std::vector<int>(w, 0));

    // фильтруем только недобитые палубы у которых еще есть пустые соседи
    BoolGrid active(h, std::vector<bool>(w, false));
    bool has_hits = false;

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (view.cells[y][x] != CellState::Hit) continue;

            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    if (!diag_ && dx != 0 && dy != 0) continue;

                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < w && ny >= 0 && ny < h && view.cells[ny][nx] == CellState::Empty) {
                        active[y][x] = true;
                        has_hits = true;
                    }
                }
            }
        }
    }

    int max_or = diag_ ? 3 : 1;

    for (const auto& [len, cnt] : cfg_.by_len) {
        if (cnt <= 0) continue;

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                for (int o = 0; o <= max_or; ++o) {
                    if (len == 1 && o > 0) break;

                    Ship probe(0, Point{x, y}, len, static_cast<Orientation>(o));
                    auto cells = probe.get_cells();

                    bool ok = true;
                    int hits_cov = 0;
                    int emp_cov = 0;

                    for (const Point& c : cells) {
                        if (c.x < 0 || c.x >= w || c.y < 0 || c.y >= h) {
                            ok = false;
                            break;
                        }

                        CellState st = view.cells[c.y][c.x];
                        if (st == CellState::Miss) {
                            ok = false;
                            break;
                        }

                        if (st == CellState::Hit) {
                            if (!active[c.y][c.x]) { // через уже потопленный ставить нельзя
                                ok = false;
                                break;
                            }
                            ++hits_cov;
                        }
                        else if (st == CellState::Empty) {
                            ++emp_cov;
                        }
                    }

                    if (!ok || emp_cov == 0) continue;

                    // позиции накрывающие раненую палубу получают большой приоритет на добивание
                    int weight = cnt;
                    if (hits_cov > 0) {
                        weight += hits_cov*500;
                    }
                    else if (has_hits) {
                        weight = 1;
                    }

                    for (const Point& c : cells) {
                        if (view.cells[c.y][c.x] == CellState::Empty) {
                            heat[c.y][c.x] += weight;
                        }
                    }
                }
            }
        }
    }

    int max_h = -1;
    std::vector<Point> best;

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (view.cells[y][x] != CellState::Empty) continue;

            if (heat[y][x] > max_h) {
                max_h = heat[y][x];
                best.clear();
                best.push_back(Point{x, y});
            }
            else if (heat[y][x] == max_h) {
                best.push_back(Point{x, y});
            }
        }
    }

    if (best.empty()) return Point{0, 0};
    std::uniform_int_distribution<size_t> dist(0, best.size() - 1);
    return best[dist(rng_)];
}
