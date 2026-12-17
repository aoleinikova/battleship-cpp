#pragma once
#include <string>
#include <memory>
#include "view/IGameView.hpp"
#include "view/MsgFormatter.hpp"
#include "core/GameCfg.hpp"

class ConsoleView : public IGameView {
private:
    std::shared_ptr<MsgFormatter> fmt_;
    Lang lang_;
    bool hide_boards_;
    int delay_ms_;

    char cell_char(CellState st, bool is_last) const;
    void draw_board(const BoardSnapshot& b, std::optional<Point> hl) const;

public:
    ConsoleView(std::shared_ptr<MsgFormatter> fmt = std::make_shared<BaseFormatter>(std::make_shared<RuDict>()),
                Lang lang = Lang::Ru,
                bool hide_boards = false,
                int delay_ms = 0);

    void on_event(const GameEvent& ev) override;
    void on_deploy_upd(const DeploySnapshot& snap) override;
    void on_game_upd(const GameSnapshot& snap) override;
    void on_game_over(const GameSnapshot& snap, int win_id) override;
    void on_tourney_rep(const TournamentReport& rep) override;
};
