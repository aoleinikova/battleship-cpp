#include <gtest/gtest.h>
#include <memory>
#include "view/MsgFormatter.hpp"
#include "view/IGameView.hpp"

TEST(ViewTest, DictsAndFormatters) {
    auto ru = std::make_shared<RuDict>();
    auto en = std::make_shared<EnDict>();

    BaseFormatter f_ru(ru);
    BaseFormatter f_en(en);
    DualFormatter f_dual(std::make_shared<BaseFormatter>(ru), std::make_shared<BaseFormatter>(en));

    GameEvent ev{GameEventType::ShotMiss, 1, "B4", 0, 0, false, "Вы", ""};
    EXPECT_EQ(f_ru.fmt(ev), "Вы -> B4: МИМО!");
    EXPECT_EQ(f_en.fmt(ev), "You -> B4: MISS!");
    EXPECT_NE(f_dual.fmt(ev).find("МИМО!"), std::string::npos);
    EXPECT_NE(f_dual.fmt(ev).find("MISS!"), std::string::npos);

    DebugFormatter f_dbg(ru);
    EXPECT_NE(f_dbg.fmt(ev).find("[CORE:"), std::string::npos);
}

TEST(ViewTest, CompositeViewBroadcast) {
    struct SpyView : public IGameView {
        int ev_cnt = 0;
        void on_event(const GameEvent&) override { ++ev_cnt; }
        void on_deploy_upd(const DeploySnapshot&) override {}
        void on_game_upd(const GameSnapshot&) override {}
        void on_game_over(const GameSnapshot&, int) override {}
        void on_tourney_rep(const TournamentReport&) override {}
    };

    auto spy1 = std::make_shared<SpyView>();
    auto spy2 = std::make_shared<SpyView>();

    CompositeView comp;
    comp.add_view(spy1);
    comp.add_view(spy2);

    comp.on_event(GameEvent{GameEventType::ShipUndone, 1});
    EXPECT_EQ(spy1->ev_cnt, 1);
    EXPECT_EQ(spy2->ev_cnt, 1);
}
