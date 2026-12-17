#include "core/Game.hpp"
#include <utility>

Game::Game(const GameCfg& cfg,
           TurnProvider turn1,
           TurnProvider turn2,
           PlaceProvider place1,
           PlaceProvider place2,
           IGameView& view,
           bool p1_starts)
    : cfg_(cfg),
      b1_(Board::make_custom(cfg.w, cfg.h)),
      fl1_(Fleet::make_custom(cfg.fleet)),
      b2_(Board::make_custom(cfg.w, cfg.h)),
      fl2_(Fleet::make_custom(cfg.fleet)),
      view_(view),
      dep1_(1, cfg.p1_deploy == DeployMode::Auto, cfg.deploy1, cfg.strict,
            cfg.diag, cfg.allow_rm, std::move(place1), view_),
      dep2_(2, cfg.p2_deploy == DeployMode::Auto, cfg.deploy2, cfg.strict,
            cfg.diag, cfg.allow_rm, std::move(place2), view_),
      turn1_(std::move(turn1)),
      turn2_(std::move(turn2)),
      p1_starts_(p1_starts) {}

/*
   make_board_snap -- собирает безопасный снимок доски для бота или экрана
   make_game_snap -- упаковывает обе доски и последнее событие хода
   run -- основной игровой цикл с проверкой победы
*/
BoardSnapshot Game::make_board_snap(const Board& b, const Fleet& fl,
                                    const std::string& title, bool hide) const {
    BoardSnapshot snap;
    snap.title = title;
    snap.w = b.get_w();
    snap.h = b.get_h();
    snap.alive = fl.get_alive();
    snap.total = fl.get_total();
    snap.cells.assign(snap.h, std::vector<CellState>(snap.w, CellState::Empty));

    for (int y = 0; y < snap.h; ++y) {
        for (int x = 0; x < snap.w; ++x) {
            CellState raw = b.show_cell(Point{x, y});
            // подменяем Ship на Empty чтобы бот не мог подглядывать чужие палубы
            snap.cells[y][x] = (hide && raw == CellState::Ship) ? CellState::Empty : raw;
        }
    }
    return snap;
}

GameSnapshot Game::make_game_snap(int turn, int active_p,
                                  bool hide1, bool hide2,
                                  std::optional<Point> last_shot, int last_owner,
                                  std::optional<GameEvent> ev) const {
    GameSnapshot snap;
    snap.turn = turn;
    snap.active_p = active_p;
    snap.b1 = make_board_snap(b1_, fl1_, cfg_.p1.title, hide1);
    snap.b2 = make_board_snap(b2_, fl2_, cfg_.p2.title, hide2);
    snap.last_shot = last_shot;
    snap.last_owner = last_owner;
    snap.last_ev = std::move(ev);
    return snap;
}

MatchResult Game::run() {
    if (cfg_.show_rules) {
        std::string flags = std::string(cfg_.diag ? "D" : "")
                          + (cfg_.auto_halo ? "H" : "")
                          + (cfg_.allow_rm ? "R" : "");
        view_.on_event(GameEvent{GameEventType::RulesSummary, 0, flags, cfg_.w, cfg_.h, cfg_.strict});
    }

    view_.on_event(GameEvent{GameEventType::DeployPhaseStart, 1, "", 0, 0, cfg_.strict, cfg_.p1.name, cfg_.p1.gen});
    dep1_.exec(b1_, fl1_);

    view_.on_event(GameEvent{GameEventType::DeployPhaseStart, 2, "", 0, 0, cfg_.strict, cfg_.p2.name, cfg_.p2.gen});
    dep2_.exec(b2_, fl2_);

    bool p1_turn = p1_starts_;
    int turn = 1;

    // в pvp прячем доску активного игрока от соперника на экране
    auto hide_flags = [&](bool is_p1) -> std::pair<bool, bool> {
        if (cfg_.reveal_all) return {false, false};
        if (cfg_.mode == GameMode::PvP) return {!is_p1, is_p1};
        return {false, true};
    };

    const PlayerId& starter = p1_turn ? cfg_.p1 : cfg_.p2;
    auto [h1_init, h2_init] = hide_flags(p1_turn);
    GameEvent start_ev{GameEventType::BattleStart, p1_turn ? 1 : 2, "", 0, 0, false, starter.name, starter.gen};
    view_.on_game_upd(make_game_snap(1, p1_turn ? 1 : 2, h1_init, h2_init, std::nullopt, 0, start_ev));

    while (!fl1_.is_defeated() && !fl2_.is_defeated()) {
        int act_id = p1_turn ? 1 : 2;
        const PlayerId& act_p = p1_turn ? cfg_.p1 : cfg_.p2;
        int target_owner = p1_turn ? 2 : 1;
        Board& target_b = p1_turn ? b2_ : b1_;
        Fleet& target_fl = p1_turn ? fl2_ : fl1_;
        TurnProvider& cur_prov = p1_turn ? turn1_ : turn2_;

        BoardSnapshot enemy_view = make_board_snap(target_b, target_fl, "Enemy", true);
        Point target = cur_prov(enemy_view);

        bool use_halo = cfg_.auto_halo && cfg_.strict;
        ShotResult res = ShootAction(target, use_halo).exec(target_b, target_fl);
        std::string c_str = std::string(1, static_cast<char>('A' + (target.x % 26))) + std::to_string(target.y + 1);

        if (res == ShotResult::Invalid) {
            view_.on_event(GameEvent{GameEventType::ShotInvalid, act_id, c_str, 0, 0, false, act_p.name});
            continue;
        }
        if (res == ShotResult::AlreadyShot) {
            view_.on_event(GameEvent{GameEventType::ShotAlreadyDone, act_id, c_str, 0, 0, false, act_p.name});
            continue;
        }

        GameEvent ev{GameEventType::ShotMiss, act_id, c_str, target_fl.get_alive(), 0, use_halo, act_p.name, act_p.gen};
        if (res == ShotResult::Miss) {
            ev.type = GameEventType::ShotMiss;
            p1_turn = !p1_turn;
        }
        else if (res == ShotResult::Hit) {
            ev.type = GameEventType::ShotHit;
        }
        else if (res == ShotResult::Killed) {
            ev.type = GameEventType::ShotKilled;
        }
        ++turn;

        auto [h1, h2] = hide_flags(p1_turn);
        view_.on_game_upd(make_game_snap(turn, p1_turn ? 1 : 2, h1, h2, target, target_owner, ev));
    }

    int win = fl2_.is_defeated() ? 1 : 2;
    view_.on_game_over(make_game_snap(turn, win, false, false, std::nullopt, 0, std::nullopt), win);
    return MatchResult{win, turn};
}
