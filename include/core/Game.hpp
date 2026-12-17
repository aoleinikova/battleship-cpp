#pragma once
#include <functional>
#include <string>
#include "model/Board.hpp"
#include "model/Fleet.hpp"
#include "core/Action.hpp"
#include "core/GameCfg.hpp"
#include "view/IGameView.hpp"
#include "core/Types.hpp"

using TurnProvider = std::function<Point(const BoardSnapshot& view)>;

struct MatchResult {
    int win_id = 0;
    int turns = 0;
};

// dip -- все зависимости прокидываются в конструктор без привязки к консоли
class Game {
private:
    GameCfg cfg_;
    Board b1_;
    Fleet fl1_;
    Board b2_;
    Fleet fl2_;

    IGameView& view_;
    DeployAction dep1_;
    DeployAction dep2_;
    TurnProvider turn1_;
    TurnProvider turn2_;
    bool p1_starts_;

    // туман войны через dto -- отдаем наружу копию без вражеских палуб
    BoardSnapshot make_board_snap(const Board& b, const Fleet& fl,
                                  const std::string& title, bool hide) const;
    GameSnapshot make_game_snap(int turn, int active_p,
                                bool hide1, bool hide2,
                                std::optional<Point> last_shot, int last_owner,
                                std::optional<GameEvent> ev) const;

public:
    Game(const GameCfg& cfg,
         TurnProvider turn1,
         TurnProvider turn2,
         PlaceProvider place1,
         PlaceProvider place2,
         IGameView& view,
         bool p1_starts = true);

    MatchResult run();
};
