#pragma once
#include <fstream>
#include <string>
#include <memory>
#include "view/IGameView.hpp"
#include "view/MsgFormatter.hpp"

class FileLogView : public IGameView {
private:
    mutable std::ofstream file_;
    std::shared_ptr<MsgFormatter> fmt_;

public:
    FileLogView(const std::string& path,
                std::shared_ptr<MsgFormatter> fmt = std::make_shared<BaseFormatter>(std::make_shared<RuDict>()));

    void on_event(const GameEvent& ev) override;
    void on_deploy_upd(const DeploySnapshot& snap) override;
    void on_game_upd(const GameSnapshot& snap) override;
    void on_game_over(const GameSnapshot& snap, int win_id) override;
    void on_tourney_rep(const TournamentReport& rep) override;
};
