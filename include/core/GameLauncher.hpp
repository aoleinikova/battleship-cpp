#pragma once
#include <string>
#include <functional>
#include <memory>
#include "core/GameCfg.hpp"
#include "view/IGameView.hpp"

using StarterProvider = std::function<bool(Lang)>;

class GameLauncher {
private:
    std::shared_ptr<MsgFormatter> make_fmt(Lang lang, MsgStyle style) const;
    std::shared_ptr<IGameView> make_view(const GameCfg& cfg, const std::string& def_log) const;

    void run_single(const GameCfg& cfg, StarterProvider ask_fn) const;
    void run_series(const GameCfg& cfg, StarterProvider ask_fn) const;
    void run_tourney(const GameCfg& cfg) const;

public:
    void launch(int argc, char* argv[]) const;
};
