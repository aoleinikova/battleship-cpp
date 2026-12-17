#include "model/Ship.hpp"
#include <stdexcept>


Ship::Ship(int id, Point start, int len, Orientation orient)
    : id_(id), start_(start), len_(len), orient_(orient), max_hits_(len), hits_(0) {
    if (len_ <= 0) {
        throw std::invalid_argument("Ship length must be positive");
    }
}



void Ship::take_hit() {
    if (hits_ < max_hits_) {
        ++hits_;
    }
}

bool Ship::is_killed() const {
    return hits_ >= max_hits_;
}



std::vector<Point> Ship::get_cells() const {
    std::vector<Point> cells;
    cells.reserve(len_);

    int dx = 0;
    int dy = 0;

    switch (orient_) {
        case Orientation::Horizontal:
            dx = 1;
            dy = 0;
            break;
        case Orientation::Vertical:
            dx = 0;
            dy = 1;
            break;
        case Orientation::DiagonalDownRight:
            dx = 1;
            dy = 1;
            break;
        case Orientation::DiagonalUpRight:
            dx = 1;
            dy = -1;
            break;
    }

    for (int i = 0; i < len_; ++i) {
        cells.push_back({start_.x + i * dx, start_.y + i*dy});
    }

    return cells;
}



int Ship::get_id() const { return id_; }
Point Ship::get_start() const { return start_; }
int Ship::get_len() const { return len_; }
Orientation Ship::get_orient() const { return orient_; }
int Ship::get_hits() const { return hits_; }
int Ship::get_max_hits() const { return max_hits_; }
