#include "view/ConsoleView.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>

ConsoleView::ConsoleView(std::shared_ptr<MsgFormatter> fmt, Lang lang, bool hide_boards, int delay_ms)
    : fmt_(std::move(fmt)), lang_(lang), hide_boards_(hide_boards), delay_ms_(delay_ms) {}

char ConsoleView::cell_char(CellState st, bool is_last) const {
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

void ConsoleView::draw_board(const BoardSnapshot& b, std::optional<Point> hl) const {
    std::string lbl = (lang_ == Lang::En) ? "Ships: " : (lang_ == Lang::Both ? "Кораблей / Ships: " : "Кораблей: ");
    std::cout << "=== " << b.title << " (" << lbl << b.alive << "/" << b.total << ") ===\n    ";

    for (int x = 0; x < b.w; ++x) {
        if (x < 26) std::cout << " " << static_cast<char>('A' + x);
        else std::cout << std::setw(2) << x;
    }
    std::cout << "\n";

    for (int y = 0; y < b.h; ++y) {
        std::cout << std::setw(3) << (y + 1) << " ";
        for (int x = 0; x < b.w; ++x) {
            bool is_last = hl.has_value() && hl->x == x && hl->y == y;
            std::cout << " " << cell_char(b.cells[y][x], is_last);
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void ConsoleView::on_event(const GameEvent& ev) {
    std::cout << fmt_->fmt(ev) << "\n";
    if (delay_ms_ > 0 && (ev.type == GameEventType::RulesSummary || ev.type == GameEventType::DeployPhaseStart)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms_));
    }
}

void ConsoleView::on_deploy_upd(const DeploySnapshot& snap) {
    draw_board(snap.board, std::nullopt);
    if (lang_ == Lang::En) std::cout << "Ships left:";
    else if (lang_ == Lang::Both) std::cout << "Осталось / Left:";
    else std::cout << "Осталось расставить:";

    for (auto it = snap.rem_by_len.rbegin(); it != snap.rem_by_len.rend(); ++it) {
        std::string unit = (lang_ == Lang::En) ? "-deck: " : "-пал: ";
        std::cout << (it->first == snap.sel_len ? " *[" : " [")
                  << it->first << unit << it->second << "]";
    }
    std::cout << "\n";
}

void ConsoleView::on_game_upd(const GameSnapshot& snap) {
    if (!hide_boards_) {
        if (lang_ == Lang::En) std::cout << "\n--- Turn #" << snap.turn << " (Next: P" << snap.active_p << ") ---\n";
        else if (lang_ == Lang::Both) std::cout << "\n--- Ход / Turn #" << snap.turn << " (P" << snap.active_p << ") ---\n";
        else std::cout << "\n--- Ход #" << snap.turn << " (Ходит: Игрок " << snap.active_p << ") ---\n";

        std::optional<Point> p1_hl = (snap.last_owner == 1) ? snap.last_shot : std::nullopt;
        std::optional<Point> p2_hl = (snap.last_owner == 2) ? snap.last_shot : std::nullopt;

        const auto& b1 = snap.b1;
        const auto& b2 = snap.b2;
        std::string h1 = b1.title + " [" + std::to_string(b1.alive) + "/" + std::to_string(b1.total) + "]";
        std::string h2 = b2.title + " [" + std::to_string(b2.alive) + "/" + std::to_string(b2.total) + "]";
        int pad = b1.w*2 + 8;

        std::cout << std::left << std::setw(pad) << h1 << "   " << h2 << "\n    ";
        for (int x = 0; x < b1.w; ++x) std::cout << " " << static_cast<char>('A' + (x % 26));
        std::cout << "       ";
        for (int x = 0; x < b2.w; ++x) std::cout << " " << static_cast<char>('A' + (x % 26));
        std::cout << "\n";

        int max_h = std::max(b1.h, b2.h);
        for (int y = 0; y < max_h; ++y) {
            if (y < b1.h) {
                std::cout << std::right << std::setw(3) << (y + 1) << " ";
                for (int x = 0; x < b1.w; ++x) {
                    bool is_last = p1_hl.has_value() && p1_hl->x == x && p1_hl->y == y;
                    std::cout << " " << cell_char(b1.cells[y][x], is_last);
                }
            }
            else {
                std::cout << std::string(pad - 4, ' ');
            }

            std::cout << "   ";
            if (y < b2.h) {
                std::cout << std::right << std::setw(3) << (y + 1) << " ";
                for (int x = 0; x < b2.w; ++x) {
                    bool is_last = p2_hl.has_value() && p2_hl->x == x && p2_hl->y == y;
                    std::cout << " " << cell_char(b2.cells[y][x], is_last);
                }
            }
            std::cout << "\n";
        }
        std::cout << std::left;
    }

    if (snap.last_ev.has_value()) {
        std::cout << ">>> " << fmt_->fmt(*snap.last_ev) << "\n\n";
        if (delay_ms_ > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms_));
        }
    }
}

void ConsoleView::on_game_over(const GameSnapshot& snap, int win_id) {
    on_game_upd(snap);
    std::cout << "==========================================\n";
    if (lang_ == Lang::En) std::cout << "   GAME OVER! PLAYER " << win_id << " WINS!\n";
    else if (lang_ == Lang::Both) std::cout << "   ИГРА ОКОНЧЕНА / GAME OVER! P" << win_id << "!\n";
    else std::cout << "   ИГРА ОКОНЧЕНА! ПОБЕДИЛ ИГРОК " << win_id << "!\n";
    std::cout << "==========================================\n";
}

void ConsoleView::on_tourney_rep(const TournamentReport& rep) {
    bool en = (lang_ == Lang::En);
    std::cout << (en ? "\n=== STRATEGY TOURNAMENT (" : "\n=== ТУРНИР СТРАТЕГИЙ (")
              << rep.games_per_pair << (en ? " games/pair) ===\n" : " игр/пара) ===\n");

    std::cout << std::left << std::setw(18) << (en ? "Strategy" : "Стратегия")
              << std::setw(10) << (en ? "Games" : "Игры")
              << std::setw(10) << (en ? "Wins" : "Победы")
              << std::setw(12) << (en ? "WinRate" : "Винрейт")
              << (en ? "Avg Turns\n" : "Ср. ходов\n")
              << std::string(64, '-') << "\n";

    for (const auto& st : rep.standings) {
        std::ostringstream wr;
        wr << std::fixed << std::setprecision(1) << st.win_rate << "%";
        std::cout << std::left << std::setw(18) << st.name << std::setw(10) << st.games
                  << std::setw(10) << st.wins << std::setw(12) << wr.str()
                  << std::fixed << std::setprecision(1) << st.avg_turns << "\n";
    }

    std::cout << (en ? "\n=== HEAD-TO-HEAD ===\n" : "\n=== ЛИЧНЫЕ ВСТРЕЧИ ===\n")
              << std::left << std::setw(18) << (en ? "Who \\ Vs" : "Кто \\ Против");
    for (const auto& st : rep.standings) std::cout << std::setw(16) << st.name;
    std::cout << "\n" << std::string(64, '-') << "\n";

    for (size_t i = 0; i < rep.standings.size(); ++i) {
        std::cout << std::left << std::setw(18) << rep.standings[i].name;
        for (size_t j = 0; j < rep.standings.size(); ++j) {
            if (i == j) std::cout << std::setw(16) << "---";
            else std::cout << std::setw(16) << (std::to_string(rep.h2h_wins[i][j]) + "/" + std::to_string(rep.games_per_pair));
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}
