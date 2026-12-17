#include "view/FileLogView.hpp"
#include <stdexcept>

FileLogView::FileLogView(const std::string& path, std::shared_ptr<MsgFormatter> fmt)
    : file_(path), fmt_(std::move(fmt)) {
    if (!file_.is_open()) throw std::runtime_error("Cannot open log file: " + path);
}

void FileLogView::on_event(const GameEvent& ev) {
    file_ << "[EVENT] " << fmt_->fmt(ev) << "\n";
}

void FileLogView::on_deploy_upd(const DeploySnapshot& snap) {
    file_ << "[DEPLOY] P" << snap.p_id << " updated.\n";
}

void FileLogView::on_game_upd(const GameSnapshot& snap) {
    std::string msg = snap.last_ev ? fmt_->fmt(*snap.last_ev) : "";
    file_ << "[TURN " << snap.turn << "] " << msg
          << " | P1: " << snap.b1.alive << ", P2: " << snap.b2.alive << "\n";
}

void FileLogView::on_game_over(const GameSnapshot& snap, int win_id) {
    on_game_upd(snap);
    file_ << "[GAME OVER] Winner: P" << win_id << "\n";
    file_.flush();
}

void FileLogView::on_tourney_rep(const TournamentReport& rep) {
    file_ << "[TOURNAMENT] Games/pair: " << rep.games_per_pair << "\n";
    for (const auto& st : rep.standings) {
        file_ << " - " << st.name << ": " << st.wins << "/" << st.games << " (" << st.win_rate << "%)\n";
    }
    file_.flush();
}
