#include <gtest/gtest.h>
#include <vector>
#include <stdexcept>
#include "placer/ShipPlacer.hpp"
#include "placer/FleetDeployer.hpp"
#include "view/NullView.hpp"

TEST(PlacerTest, StrictVsLoose) {
    Board b = Board::make_square(6);
    ShipPlacer strict;
    LooseShipPlacer loose;

    Ship s1(1, {1, 1}, 2, Orientation::Horizontal);
    Ship s2(2, {3, 2}, 1, Orientation::Horizontal);

    EXPECT_TRUE(strict.try_place(b, s1));
    EXPECT_FALSE(strict.can_place(b, s2));
    EXPECT_TRUE(loose.can_place(b, s2));
    EXPECT_TRUE(loose.try_place(b, s2));

    strict.remove(b, s1);
    EXPECT_EQ(b.show_cell({1, 1}), CellState::Empty);
}

TEST(PlacerTest, AutoDeployBacktrack) {
    Board b = Board::make_classic();
    Fleet fl = Fleet::make_classic();
    ShipPlacer placer;

    AutoDeployer dep(placer, DeployStyle::EdgeDefense, false);
    dep.deploy(b, fl);

    EXPECT_EQ(fl.get_unplaced().size(), 0u);
    EXPECT_EQ(fl.get_ships().size(), 10u);

    // на поле 5x5 классический флот из 10 кораблей влезть не может
    Board tiny = Board::make_square(5);
    Fleet fl2 = Fleet::make_classic();
    EXPECT_THROW(dep.deploy(tiny, fl2), std::runtime_error);
}

TEST(PlacerTest, ManualDeployUndoAndRemove) {
    Board b = Board::make_square(6);
    Fleet fl = Fleet::make_custom(FleetCfg{{{2, 1}, {1, 1}}});
    ShipPlacer placer;
    NullView view;

    std::vector<DeployCommand> cmds = {
        {DeployCommandType::Place, {0, 0}, Orientation::Horizontal, 0},
        {DeployCommandType::Undo, {0, 0}, Orientation::Horizontal, 0},
        {DeployCommandType::Place, {1, 1}, Orientation::Horizontal, 0},
        {DeployCommandType::SelectLength, {0, 0}, Orientation::Horizontal, 1},
        {DeployCommandType::Place, {4, 4}, Orientation::Horizontal, 0}
    };
    size_t step = 0;
    auto prov = [&](int, bool, bool, bool) { return cmds[step++]; };

    ManualDeployer dep(placer, 1, prov, view, false, true);
    dep.deploy(b, fl);

    EXPECT_EQ(fl.get_unplaced().size(), 0u);
    EXPECT_EQ(b.show_cell({0, 0}), CellState::Empty);
    EXPECT_EQ(b.show_cell({1, 1}), CellState::Ship);
    EXPECT_EQ(b.show_cell({4, 4}), CellState::Ship);
}
