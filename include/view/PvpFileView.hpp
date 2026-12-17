#pragma once
#include <string>
#include "view/IGameView.hpp"
#include "core/GameCfg.hpp"

class PvpFileView : public IGameView {
private:
    std::string path_;
    Lang lang_;
    char cell_char(CellState st, bool is_last) const;

public:
    explicit PvpFileView(std::string path = "pvp_board.txt", Lang lang = Lang::Ru);

    void on_event(const GameEvent&) override {}
    void on_deploy_upd(const DeploySnapshot& snap) override;
    void on_game_upd(const GameSnapshot& snap) override;
    void on_game_over(const GameSnapshot& snap, int win_id) override;
    void on_tourney_rep(const TournamentReport&) override {}
};
