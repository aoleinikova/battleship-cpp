#include "model/Board.hpp"
#include <stdexcept>


Board::Board(int w, int h)
    : w_(w), h_(h) {
    if (w_ <= 0 || h_ <= 0 || w_ > 100 || h_ > 100) {
        throw std::invalid_argument("Board dimensions must be positive");
    }
    grid_.assign(h_, std::vector<CellState>(w_, CellState::Empty));
    ids_.assign(h_, std::vector<int>(w_, 0));
}

Board Board::make_classic() { return Board(10, 10); }
Board Board::make_square(int sz) { return Board(sz, sz); }
Board Board::make_custom(int w, int h) { return Board(w, h); }



bool Board::is_valid_pt(Point p) const {
    return p.x >= 0 && p.x < w_ && p.y >= 0 && p.y < h_;
}

CellState Board::show_cell(Point p) const {
    if (!is_valid_pt(p)) {
        throw std::out_of_range("Coordinate is out of board bounds");
    }
    return grid_[p.y][p.x];
}

int Board::get_ship_id(Point p) const {
    if (!is_valid_pt(p)) {
        throw std::out_of_range("Coordinate is out of board bounds");
    }
    return ids_[p.y][p.x];
}

int Board::get_w() const { return w_; }
int Board::get_h() const { return h_; }



void Board::mark_miss(Point p) {
    if (is_valid_pt(p) && grid_[p.y][p.x] == CellState::Empty) {
        grid_[p.y][p.x] = CellState::Miss;
    }
}

ShotResult Board::shot(Point p) {
    if (!is_valid_pt(p)) {
        return ShotResult::Invalid;
    }

    CellState& cur = grid_[p.y][p.x];

    switch (cur) {
        case CellState::Empty:
            cur = CellState::Miss;
            return ShotResult::Miss;

        case CellState::Ship:
            cur = CellState::Hit;
            return ShotResult::Hit;

        case CellState::Miss:
        case CellState::Hit:
            return ShotResult::AlreadyShot;
    }

    return ShotResult::Invalid;
}
