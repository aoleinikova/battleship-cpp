#include "core/GameLauncher.hpp"
#include "core/ArgParser.hpp"
#include "core/Game.hpp"
#include "view/ConsoleView.hpp"
#include "view/FileLogView.hpp"
#include "view/PvpFileView.hpp"
#include "view/NullView.hpp"
#include "view/ConsoleInput.hpp"
#include "strategy/RandStrat.hpp"
#include "strategy/HuntStrat.hpp"
#include "strategy/ProbStrat.hpp"
#include <random>
#include <array>
#include <vector>

namespace {
std::string diff_name(BotDifficulty d) {
    if (d == BotDifficulty::Easy) return "Easy (Random)";
    if (d == BotDifficulty::Medium) return "Medium (Hunt)";
    return "Hard (ProbMap)";
}

TurnProvider make_bot(BotDifficulty diff, const GameCfg& cfg) {
    return [diff, cfg](const BoardSnapshot& view) {
        if (diff == BotDifficulty::Easy) {
            static RandStrat s;
            return s.next_shot(view);
        }
        if (diff == BotDifficulty::Medium) {
            HuntStrat s(cfg.diag);
            return s.next_shot(view);
        }
        ProbStrat s(cfg.fleet, cfg.diag);
        return s.next_shot(view);
    };
}

bool pick_starter(FirstTurnRule rule, Lang lang, const StarterProvider& ask_fn) {
    if (rule == FirstTurnRule::Player1) return true;
    if (rule == FirstTurnRule::Player2) return false;
    if (rule == FirstTurnRule::Random) {
        static std::mt19937 rng(std::random_device{}());
        return (rng() % 2) == 0;
    }
    return ask_fn ? ask_fn(lang) : true;
}
}

std::shared_ptr<MsgFormatter> GameLauncher::make_fmt(Lang lang, MsgStyle style) const {
    auto build_one = [style](std::shared_ptr<MsgDict> d) -> std::shared_ptr<MsgFormatter> {
        if (style == MsgStyle::Rules) return std::make_shared<RulesFormatter>(std::move(d));
        if (style == MsgStyle::Commentator) return std::make_shared<DebugFormatter>(std::move(d));
        return std::make_shared<BaseFormatter>(std::move(d));
    };

    std::shared_ptr<MsgDict> d_ru = (style == MsgStyle::Polite)
        ? std::static_pointer_cast<MsgDict>(std::make_shared<PoliteRuDict>())
        : std::static_pointer_cast<MsgDict>(std::make_shared<RuDict>());

    std::shared_ptr<MsgDict> d_en = (style == MsgStyle::Polite)
        ? std::static_pointer_cast<MsgDict>(std::make_shared<PoliteEnDict>())
        : std::static_pointer_cast<MsgDict>(std::make_shared<EnDict>());

    if (lang == Lang::En) return build_one(d_en);
    if (lang == Lang::Both) return std::make_shared<DualFormatter>(build_one(d_ru), build_one(d_en));
    return build_one(d_ru);
}

std::shared_ptr<IGameView> GameLauncher::make_view(const GameCfg& cfg, const std::string& def_log) const {
    bool is_pvp = (cfg.mode == GameMode::PvP && cfg.session != SessionMode::StrategyTournament && !cfg.pvp_path.empty());
    auto comp = std::make_shared<CompositeView>();
    comp->add_view(std::make_shared<ConsoleView>(make_fmt(cfg.lang, cfg.msg_style), cfg.lang, is_pvp, cfg.delay_ms));

    if (cfg.file_log) {
        std::string path = (cfg.log_path == "battle.log") ? def_log : cfg.log_path;
        comp->add_view(std::make_shared<FileLogView>(path, make_fmt(cfg.lang, MsgStyle::Classic)));
    }
    if (is_pvp) comp->add_view(std::make_shared<PvpFileView>(cfg.pvp_path, cfg.lang));
    return comp;
}

void GameLauncher::run_single(const GameCfg& cfg, StarterProvider ask_fn) const {
    auto view = make_view(cfg, "battle.log");
    bool p1_starts = pick_starter(cfg.first_turn, cfg.lang, ask_fn);

    TurnProvider p1 = (cfg.mode == GameMode::EvE)
        ? make_bot(cfg.bot1_diff, cfg)
        : [l = cfg.lang](const BoardSnapshot& v) { return ConsoleInput::read_shot(v, l); };

    TurnProvider p2 = (cfg.mode == GameMode::PvP)
        ? [l = cfg.lang](const BoardSnapshot& v) { return ConsoleInput::read_shot(v, l); }
        : make_bot(cfg.bot2_diff, cfg);

    auto manual_in = [l = cfg.lang](int len, bool d, bool u, bool r) {
        return ConsoleInput::read_deploy(len, d, u, r, l);
    };

    Game game(cfg, p1, p2, manual_in, manual_in, *view, p1_starts);
    game.run();
}

void GameLauncher::run_series(const GameCfg& cfg, StarterProvider ask_fn) const {
    auto view = make_view(cfg, "tournament.log");
    int w1 = 0, w2 = 0, match_num = 1;
    bool init_p1 = pick_starter(cfg.first_turn, cfg.lang, ask_fn);
    bool cur_p1 = init_p1;

    view->on_event(GameEvent{GameEventType::SeriesStart, 0, "", cfg.target_wins});
    while (w1 < cfg.target_wins && w2 < cfg.target_wins) {
        view->on_event(GameEvent{GameEventType::SeriesMatchHeader, match_num, "", w1, w2});

        TurnProvider p1 = (cfg.mode == GameMode::EvE)
            ? make_bot(cfg.bot1_diff, cfg)
            : [l = cfg.lang](const BoardSnapshot& v) { return ConsoleInput::read_shot(v, l); };

        TurnProvider p2 = (cfg.mode == GameMode::PvP)
            ? [l = cfg.lang](const BoardSnapshot& v) { return ConsoleInput::read_shot(v, l); }
            : make_bot(cfg.bot2_diff, cfg);

        auto manual_in = [l = cfg.lang](int len, bool d, bool u, bool r) {
            return ConsoleInput::read_deploy(len, d, u, r, l);
        };

        Game game(cfg, p1, p2, manual_in, manual_in, *view, cur_p1);
        MatchResult res = game.run();
        if (res.win_id == 1) ++w1;
        else ++w2;

        if (cfg.series_turn == SeriesTurnRule::Alternate) cur_p1 = !cur_p1;
        else if (cfg.series_turn == SeriesTurnRule::Winner) cur_p1 = (res.win_id == 1);
        else cur_p1 = init_p1;
        ++match_num;
    }

    int champ = (w1 >= cfg.target_wins) ? 1 : 2;
    view->on_event(GameEvent{GameEventType::SeriesChampion, champ, "", w1, w2});
}

void GameLauncher::run_tourney(const GameCfg& cfg) const {
    NullView silent;
    GameCfg sim = cfg;
    sim.mode = GameMode::EvE;
    sim.p1_deploy = DeployMode::Auto;
    sim.p2_deploy = DeployMode::Auto;

    std::array<BotDifficulty, 3> diffs = {BotDifficulty::Easy, BotDifficulty::Medium, BotDifficulty::Hard};
    int wins[3] = {0, 0, 0};
    int games[3] = {0, 0, 0};
    long long win_turns[3] = {0, 0, 0};
    std::vector<std::vector<int>> h2h(3, std::vector<int>(3, 0));

    for (int i = 0; i < 3; ++i) {
        for (int j = i + 1; j < 3; ++j) {
            TurnProvider p1 = make_bot(diffs[i], sim);
            TurnProvider p2 = make_bot(diffs[j], sim);
            for (int g = 0; g < cfg.tourney_games; ++g) {
                Game game(sim, p1, p2, nullptr, nullptr, silent, (g % 2 == 0));
                MatchResult res = game.run();
                games[i]++;
                games[j]++;
                if (res.win_id == 1) {
                    wins[i]++;
                    h2h[i][j]++;
                    win_turns[i] += res.turns;
                }
                else {
                    wins[j]++;
                    h2h[j][i]++;
                    win_turns[j] += res.turns;
                }
            }
        }
    }

    TournamentReport rep{cfg.tourney_games, cfg.w, cfg.h, cfg.diag, cfg.strict, {}, h2h};
    for (int i = 0; i < 3; ++i) {
        double wr = games[i] > 0 ? (100.0 * wins[i] / games[i]) : 0.0;
        double avg = wins[i] > 0 ? (static_cast<double>(win_turns[i]) / wins[i]) : 0.0;
        rep.standings.push_back(StrategyStats{diff_name(diffs[i]), games[i], wins[i], wr, avg});
    }

    auto view = make_view(cfg, "strategy_tournament.log");
    view->on_tourney_rep(rep);
}

void GameLauncher::launch(int argc, char* argv[]) const {
    GameCfg cfg = ArgParser::parse(argc, argv);
    cfg.validate();
    StarterProvider ask_fn = [](Lang l) { return StarterPrompt::ask_starter(l); };
    if (cfg.session == SessionMode::Single) run_single(cfg, ask_fn);
    else if (cfg.session == SessionMode::Series) run_series(cfg, ask_fn);
    else run_tourney(cfg);
}
