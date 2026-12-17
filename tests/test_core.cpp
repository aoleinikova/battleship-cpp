#include <gtest/gtest.h>
#include <stdexcept>
#include "core/GameCfg.hpp"
#include "core/Action.hpp"
#include "core/Game.hpp"
#include "placer/ShipPlacer.hpp"
#include "strategy/RandStrat.hpp"
#include "view/NullView.hpp"

TEST(CoreTest, CfgValidation) {
    GameCfg ok;
    EXPECT_NO_THROW(ok.validate());

    GameCfg bad_sz;
    bad_sz.w = 3;
    EXPECT_THROW(bad_sz.validate(), std::invalid_argument);

    GameCfg huge_fleet;
    huge_fleet.w = 5;
    huge_fleet.h = 5;
    huge_fleet.strict = true;
    huge_fleet.fleet = {{{4, 5}}};
    EXPECT_THROW(huge_fleet.validate(), std::invalid_argument);
}

TEST(CoreTest, ShootActionAndHalo) {
    Board b = Board::make_square(5);
    Fleet fl = Fleet::make_custom(FleetCfg{{{1, 1}}});
    ShipPlacer p;
    Ship s(1, {2, 2}, 1, Orientation::Horizontal);

    ASSERT_TRUE(p.try_place(b, s));
    fl.reg_ship(s);

    ShootAction act({2, 2}, true);
    EXPECT_EQ(act.exec(b, fl), ShotResult::Killed);
    EXPECT_TRUE(fl.is_defeated());
    // проверяем что ореол вокруг (2,2) отметился промахами
    EXPECT_EQ(b.show_cell({1, 1}), CellState::Miss);
    EXPECT_EQ(b.show_cell({3, 3}), CellState::Miss);
}

TEST(CoreTest, FullAutoMatchCompletes) {
    GameCfg cfg;
    cfg.mode = GameMode::EvE;
    cfg.p1_deploy = DeployMode::Auto;
    cfg.p2_deploy = DeployMode::Auto;
    cfg.delay_ms = 0;
    cfg.file_log = false;

    RandStrat b1, b2;
    NullView view;

    Game game(
        cfg,
        [&](const BoardSnapshot& v) { return b1.next_shot(v); },
        [&](const BoardSnapshot& v) { return b2.next_shot(v); },
        nullptr,
        nullptr,
        view,
        true
    );

    MatchResult res = game.run();
    EXPECT_TRUE(res.win_id == 1 || res.win_id == 2);
    EXPECT_GT(res.turns, 0);
}
