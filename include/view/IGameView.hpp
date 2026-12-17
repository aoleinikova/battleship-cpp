#pragma once
#include <string>
#include <vector>
#include <memory>
#include "view/GameSnapshot.hpp"
#include "view/MsgFormatter.hpp"

// наблюдатель + isp -- ядро кидает события не зная куда идет вывод
class IGameView {
public:
    virtual ~IGameView() = default;

    virtual void on_event(const GameEvent& ev) = 0;
    virtual void on_deploy_upd(const DeploySnapshot& snap) = 0;
    virtual void on_game_upd(const GameSnapshot& snap) = 0;
    virtual void on_game_over(const GameSnapshot& snap, int win_id) = 0;
    virtual void on_tourney_rep(const TournamentReport& rep) = 0;
};


// компоновщик -- объединяем консоль лог и файл pvp в один интерфейс
class CompositeView : public IGameView {
private:
    std::vector<std::shared_ptr<IGameView>> views_;

public:
    void add_view(std::shared_ptr<IGameView> view) {
        if (view) views_.push_back(std::move(view));
    }

    void on_event(const GameEvent& ev) override {
        for (auto& v : views_) v->on_event(ev);
    }
    void on_deploy_upd(const DeploySnapshot& snap) override {
        for (auto& v : views_) v->on_deploy_upd(snap);
    }
    void on_game_upd(const GameSnapshot& snap) override {
        for (auto& v : views_) v->on_game_upd(snap);
    }
    void on_game_over(const GameSnapshot& snap, int win_id) override {
        for (auto& v : views_) v->on_game_over(snap, win_id);
    }
    void on_tourney_rep(const TournamentReport& rep) override {
        for (auto& v : views_) v->on_tourney_rep(rep);
    }
};
