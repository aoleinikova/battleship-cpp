#include <gtest/gtest.h>
#include <stdexcept>
#include "model/Ship.hpp"
#include "model/Fleet.hpp"
#include "model/Board.hpp"
#include "placer/ShipPlacer.hpp"

TEST(ModelTest, ShipHitsAndCells) {
    Ship s(1, {2, 3}, 3, Orientation::Horizontal);
    EXPECT_EQ(s.get_id(), 1);
    EXPECT_EQ(s.get_len(), 3);
    EXPECT_FALSE(s.is_killed());

    s.take_hit();
    s.take_hit();
    EXPECT_EQ(s.get_hits(), 2);

    s.take_hit();
    EXPECT_TRUE(s.is_killed());
    s.take_hit();
    EXPECT_EQ(s.get_hits(), 3);

    EXPECT_THROW(Ship(2, {0, 0}, 0, Orientation::Vertical), std::invalid_argument);

    Ship diag(3, {1, 2}, 2, Orientation::DiagonalDownRight);
    auto cells = diag.get_cells();
    ASSERT_EQ(cells.size(), 2u);
    EXPECT_EQ(cells[0], (Point{1, 2}));
    EXPECT_EQ(cells[1], (Point{2, 3}));
}


TEST(ModelTest, FleetKillAndUnreg) {
    Fleet fl = Fleet::make_custom(FleetCfg{{{2, 1}, {1, 1}}});
    EXPECT_EQ(fl.get_total(), 2);
    EXPECT_EQ(fl.get_unplaced().size(), 2u);

    Ship s1(1, {0, 0}, 2, Orientation::Horizontal);
    Ship s2(2, {5, 5}, 1, Orientation::Horizontal);
    fl.reg_ship(s1);
    fl.reg_ship(s2);
    EXPECT_EQ(fl.get_unplaced().size(), 0u);

    EXPECT_EQ(fl.reg_hit(1), ShotResult::Hit);
    EXPECT_EQ(fl.get_ship_stat(1), ShipStatus::Damaged);

    EXPECT_EQ(fl.reg_hit(1), ShotResult::Killed);
    EXPECT_EQ(fl.get_ship_stat(1), ShipStatus::Dead);
    EXPECT_EQ(fl.get_alive(), 1);
    EXPECT_EQ(fl.get_dead(), 1);
    EXPECT_EQ(fl.reg_hit(1), ShotResult::AlreadyShot);

    fl.unreg_ship(2);
    EXPECT_EQ(fl.get_unplaced().size(), 1u);
    EXPECT_EQ(fl.reg_hit(99), ShotResult::Invalid);
    EXPECT_THROW(fl.get_ship(99), std::out_of_range);
}


TEST(ModelTest, BoardShotsAndBounds) {
    Board b = Board::make_square(5);
    ShipPlacer p;
    Ship s(10, {2, 2}, 1, Orientation::Horizontal);
    ASSERT_TRUE(p.try_place(b, s));

    EXPECT_EQ(b.shot({-1, 0}), ShotResult::Invalid);
    EXPECT_EQ(b.shot({0, 0}), ShotResult::Miss);
    EXPECT_EQ(b.shot({0, 0}), ShotResult::AlreadyShot);

    EXPECT_EQ(b.shot({2, 2}), ShotResult::Hit);
    EXPECT_EQ(b.shot({2, 2}), ShotResult::AlreadyShot);

    b.mark_miss({1, 1});
    EXPECT_EQ(b.show_cell({1, 1}), CellState::Miss);
    b.mark_miss({2, 2});
    EXPECT_EQ(b.show_cell({2, 2}), CellState::Hit);

    EXPECT_THROW(b.show_cell({10, 0}), std::out_of_range);
    EXPECT_THROW(Board::make_square(0), std::invalid_argument);
}
