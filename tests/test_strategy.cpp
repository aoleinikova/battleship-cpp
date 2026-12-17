#include <gtest/gtest.h>
#include "strategy/RandStrat.hpp"
#include "strategy/HuntStrat.hpp"
#include "strategy/ProbStrat.hpp"

namespace {
BoardSnapshot empty_snap(int w, int h) {
    BoardSnapshot s;
    s.w = w;
    s.h = h;
    s.cells.assign(h, std::vector<CellState>(w, CellState::Empty));
    return s;
}
}

TEST(StrategyTest, RandomValidShot) {
    BoardSnapshot v = empty_snap(4, 4);
    v.cells[0][0] = CellState::Miss;
    RandStrat bot;

    Point p = bot.next_shot(v);
    EXPECT_GE(p.x, 0);
    EXPECT_LT(p.x, 4);
    EXPECT_GE(p.y, 0);
    EXPECT_LT(p.y, 4);
    EXPECT_EQ(v.cells[p.y][p.x], CellState::Empty);
}

TEST(StrategyTest, HuntFinishesLine) {
    BoardSnapshot v = empty_snap(6, 6);
    // две раненые палубы по горизонтали -- бот обязан бить в (1,2) или (4,2)
    v.cells[2][2] = CellState::Hit;
    v.cells[2][3] = CellState::Hit;

    HuntStrat bot(false);
    Point p = bot.next_shot(v);
    EXPECT_EQ(p.y, 2);
    EXPECT_TRUE(p.x == 1 || p.x == 4);
}

TEST(StrategyTest, ProbMapFocusesWounded) {
    BoardSnapshot v = empty_snap(5, 5);
    v.cells[1][1] = CellState::Hit;
    v.cells[0][1] = CellState::Miss;
    v.cells[1][0] = CellState::Miss;
    v.cells[2][1] = CellState::Miss;

    // единственный свободный сосед у (1,1) это (2,1) по X -> x=2, y=1
    FleetCfg cfg{{{2, 1}}};
    ProbStrat bot(cfg, false);
    Point p = bot.next_shot(v);
    EXPECT_EQ(p, (Point{2, 1}));
}
