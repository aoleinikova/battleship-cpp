#include "placer/ShipPlacer.hpp"


PlacementInfo ShipPlacer::check_place(const Board& b, const Ship& s, int rad) const {
    PlacementInfo info;

    for (const Point& p : s.get_cells()) {
        if (!b.is_valid_pt(p)) {
            info.out = true;
            return info;
        }

        if (b.show_cell(p) != CellState::Empty) {
            info.coll = true;
        }

        if (rad > 0) {
            for (int dy = -rad; dy <= rad; ++dy) {
                for (int dx = -rad; dx <= rad; ++dx) {
                    if (dx == 0 && dy == 0) continue;
                    Point nb{p.x + dx, p.y + dy};
                    if (b.is_valid_pt(nb) && b.show_cell(nb) != CellState::Empty) {
                        info.rad = true;
                    }
                }
            }
        }
    }

    return info;
}



bool ShipPlacer::put_ship(Board& b, const Ship& s) const {
    for (const Point& p : s.get_cells()) {
        b.grid_[p.y][p.x] = CellState::Ship;
        b.ids_[p.y][p.x] = s.get_id();
    }
    return true;
}

void ShipPlacer::del_ship(Board& b, const Ship& s) const {
    for (const Point& p : s.get_cells()) {
        if (b.is_valid_pt(p) && b.ids_[p.y][p.x] == s.get_id()) {
            b.grid_[p.y][p.x] = CellState::Empty;
            b.ids_[p.y][p.x] = 0;
        }
    }
}



bool ShipPlacer::can_place(const Board& b, const Ship& s) const {
    PlacementInfo info = check_place(b, s, 1);
    return !info.out && !info.coll && !info.rad;
}

bool ShipPlacer::try_place(Board& b, const Ship& s) const {
    if (!can_place(b, s)) {
        return false;
    }
    return put_ship(b, s);
}

void ShipPlacer::remove(Board& b, const Ship& s) const {
    del_ship(b, s);
}



bool LooseShipPlacer::can_place(const Board& b, const Ship& s) const {
    PlacementInfo info = check_place(b, s, 0);
    return !info.out && !info.coll;
}
