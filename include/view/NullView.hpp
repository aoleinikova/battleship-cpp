#pragma once
#include "view/IGameView.hpp"

class NullView : public IGameView {
public:
    void on_event(const GameEvent&) override {}
    void on_deploy_upd(const DeploySnapshot&) override {}
    void on_game_upd(const GameSnapshot&) override {}
    void on_game_over(const GameSnapshot&, int) override {}
    void on_tourney_rep(const TournamentReport&) override {}
};
