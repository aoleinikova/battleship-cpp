#include "view/PvpFileView.hpp"
#include <fstream>
#include <iomanip>
#include <algorithm>

PvpFileView::PvpFileView(std::string path, Lang lang)
    : path_(std::move(path)), lang_(lang) {}

char PvpFileView::cell_char(CellState st, bool is_last) const {
    if (is_last) {
        if (st == CellState::Hit) return '@';
        if (st == CellState::Miss) return 'o';
    }
    switch (st) {
        case CellState::Empty: return '.';
        case CellState::Ship:  return '#';
        case CellState::Miss:  return '*';
        case CellState::Hit:   return 'X';
    }
    return '?';
}

void PvpFileView::on_deploy_upd(const DeploySnapshot& snap) {
    std::ofstream out(path_, std::ios::trunc);
    if (!out.is_open()) return;

    const auto& b = snap.board;
    out << (lang_ == Lang::En ? "=== DEPLOY: " : "=== РАССТАНОВКА: ") << b.title << " ===\n    ";
    for (int x = 0; x < b.w; ++x) out << " " << static_cast<char>('A' + (x % 26));
    out << "\n";

    for (int y = 0; y < b.h; ++y) {
        out << std::setw(3) << (y + 1) << " ";
        for (int x = 0; x < b.w; ++x) out << " " << cell_char(b.cells[y][x], false);
        out << "\n";
    }
}

void PvpFileView::on_game_upd(const GameSnapshot& snap) {
    std::ofstream out(path_, std::ios::trunc);
    if (!out.is_open()) return;

    const auto& b1 = snap.b1;
    const auto& b2 = snap.b2;
    std::optional<Point> p1_h = (snap.last_owner == 1) ? snap.last_shot : std::nullopt;
    std::optional<Point> p2_h = (snap.last_owner == 2) ? snap.last_shot : std::nullopt;

    if (lang_ == Lang::En) out << "=== TURN #" << snap.turn << " | ACTIVE: P" << snap.active_p << " ===\n";
    else out << "=== ХОД #" << snap.turn << " | ХОДИТ: ИГРОК " << snap.active_p << " ===\n";

    std::string h1 = b1.title + " [" + std::to_string(b1.alive) + "/" + std::to_string(b1.total) + "]";
    std::string h2 = b2.title + " [" + std::to_string(b2.alive) + "/" + std::to_string(b2.total) + "]";
    int pad = b1.w*2 + 8;

    out << std::left << std::setw(pad) << h1 << "   " << h2 << "\n    ";
    for (int x = 0; x < b1.w; ++x) out << " " << static_cast<char>('A' + (x % 26));
    out << "       ";
    for (int x = 0; x < b2.w; ++x) out << " " << static_cast<char>('A' + (x % 26));
    out << "\n";

    int max_h = std::max(b1.h, b2.h);
    for (int y = 0; y < max_h; ++y) {
        if (y < b1.h) {
            out << std::right << std::setw(3) << (y + 1) << " ";
            for (int x = 0; x < b1.w; ++x)
                out << " " << cell_char(b1.cells[y][x], p1_h && p1_h->x == x && p1_h->y == y);
        }
        else out << std::string(pad - 4, ' ');

        out << "   ";
        if (y < b2.h) {
            out << std::right << std::setw(3) << (y + 1) << " ";
            for (int x = 0; x < b2.w; ++x)
                out << " " << cell_char(b2.cells[y][x], p2_h && p2_h->x == x && p2_h->y == y);
        }
        out << "\n";
    }
}

void PvpFileView::on_game_over(const GameSnapshot& snap, int win_id) {
    on_game_upd(snap);
    std::ofstream out(path_, std::ios::app);
    if (out.is_open()) {
        out << (lang_ == Lang::En ? "\n=== PLAYER " : "\n=== ПОБЕДИЛ ИГРОК ")
            << win_id << (lang_ == Lang::En ? " WINS! ===\n" : "! ===\n");
    }
}
