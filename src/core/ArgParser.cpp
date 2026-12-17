#include "core/ArgParser.hpp"
#include "view/HelpDict.hpp"
#include "view/ConsoleMenu.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cstdlib>
#include <cctype>

namespace {
const std::string ADMIN_PASS = "battleship++";

DeployMode parse_deploy(const std::string& val) {
    if (val == "manual" || val == "human") return DeployMode::Manual;
    if (val == "auto" || val == "bot") return DeployMode::Auto;
    throw std::invalid_argument("Unknown deploy mode: " + val);
}

BotDifficulty parse_diff(const std::string& val) {
    if (val == "easy" || val == "random") return BotDifficulty::Easy;
    if (val == "medium" || val == "hunt") return BotDifficulty::Medium;
    if (val == "hard" || val == "pro") return BotDifficulty::Hard;
    throw std::invalid_argument("Unknown bot difficulty: " + val);
}

Lang parse_lang(const std::string& val) {
    if (val == "ru") return Lang::Ru;
    if (val == "en") return Lang::En;
    if (val == "both" || val == "dual") return Lang::Both;
    throw std::invalid_argument("Unknown language: " + val);
}

void apply_mode(GameCfg& cfg, const std::string& m) {
    bool en = (cfg.lang == Lang::En);
    if (m == "pvp" || m == "human") {
        cfg.mode = GameMode::PvP;
        cfg.p1_deploy = DeployMode::Manual;
        cfg.p2_deploy = DeployMode::Manual;
        cfg.p1 = en ? PlayerId{"Player 1", "Player 1", "Player 1"} : PlayerId{"Игрок 1", "флота Игрока 1", "Игрок 1"};
        cfg.p2 = en ? PlayerId{"Player 2", "Player 2", "Player 2"} : PlayerId{"Игрок 2", "флота Игрока 2", "Игрок 2"};
    }
    else if (m == "pve") {
        cfg.mode = GameMode::PvE;
        cfg.p1_deploy = DeployMode::Manual;
        cfg.p2_deploy = DeployMode::Auto;
        cfg.p1 = en ? PlayerId{"You", "Your fleet", "You"} : PlayerId{"Вы", "Вашего флота", "Вы"};
        cfg.p2 = en ? PlayerId{"Opponent", "Opponent fleet", "Opponent"} : PlayerId{"Ваш противник", "флота противника", "Ваш противник"};
    }
    else if (m == "eve" || m == "bot") {
        cfg.mode = GameMode::EvE;
        cfg.p1_deploy = DeployMode::Auto;
        cfg.p2_deploy = DeployMode::Auto;
        cfg.reveal_all = true;
        cfg.p1 = en ? PlayerId{"Bot 1", "Bot 1", "Bot 1"} : PlayerId{"Бот 1", "флота Бота 1", "Бот 1"};
        cfg.p2 = en ? PlayerId{"Bot 2", "Bot 2", "Bot 2"} : PlayerId{"Бот 2", "флота Бота 2", "Бот 2"};
    }
    else throw std::invalid_argument("Unknown mode: " + m);
}

void prompt_quick_lang(GameCfg& cfg) {
    std::cout << "Для выбора языка и других параметров перезапустите игру с --menu или --help,\n"
              << "либо смените язык прямо сейчас.\n"
              << "Restart with --menu or --help for more options, or switch language now (1 - Ru, 2 - En, 3 - Both): ";
    std::string line;
    if (std::getline(std::cin, line) && !line.empty()) {
        if (line == "2" || line == "en" || line == "EN") cfg.lang = Lang::En;
        else if (line == "3" || line == "both") cfg.lang = Lang::Both;
    }
    if (cfg.lang == Lang::En && cfg.mode == GameMode::PvE) {
        cfg.p1 = {"You", "Your fleet", "You"};
        cfg.p2 = {"Opponent", "Opponent fleet", "Opponent"};
    }
}
}

bool ArgParser::check_pwd() {
    std::cout << "Enter admin password (++): ";
    std::string pass;
    if (!std::getline(std::cin, pass) || pass != ADMIN_PASS) {
        throw std::runtime_error("Access denied: invalid password.");
    }
    return true;
}

void ArgParser::print_help(bool adv, Lang lang) {
    std::unique_ptr<HelpDict> dict;
    if (lang == Lang::Ru) dict = std::make_unique<RuHelpDict>();
    else if (lang == Lang::En) dict = std::make_unique<EnHelpDict>();
    else dict = std::make_unique<DualHelpDict>(RuHelpDict(), EnHelpDict());

    std::cout << dict->basic;
    if (adv) std::cout << dict->adv;
}

GameCfg ArgParser::parse(int argc, char* argv[]) {
    GameCfg cfg;
    std::vector<std::string> pos;
    bool need_auth = false;
    bool lang_set = false;
    Lang help_lang = Lang::Both;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--lang" && i + 1 < argc) {
            cfg.lang = parse_lang(argv[++i]);
            help_lang = cfg.lang;
            lang_set = true;
        }
    }

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") { print_help(false, help_lang); std::exit(0); }
        else if (arg == "--help++" || arg == "help++") {
            check_pwd();
            print_help(true, help_lang);
            std::exit(0);
        }
        else if (arg == "--menu++" || arg == "menu++") {
            check_pwd();
            return ConsoleMenu::build_cfg(true);
        }
        else if (arg == "--menu" || arg == "-m") return ConsoleMenu::build_cfg(false);
        else if (arg == "--lang" && i + 1 < argc) { ++i; }
        else if (arg == "--rules") cfg.show_rules = true;
        else if (arg == "--no-halo") cfg.auto_halo = false;
        else if (arg == "--no-remove") cfg.allow_rm = false;
        else if (arg == "--diag") cfg.diag = true;
        else if (arg == "--loose") cfg.strict = false;
        else if (arg == "--reveal") { need_auth = true; cfg.reveal_all = true; }
        else if (arg == "--delay" && i + 1 < argc) { need_auth = true; cfg.delay_ms = std::stoi(argv[++i]); }
        else if (arg == "--no-log") { need_auth = true; cfg.file_log = false; }
        else if (arg == "--log" && i + 1 < argc) { need_auth = true; cfg.log_path = argv[++i]; }
        else if (arg == "--session" && i + 1 < argc) {
            std::string s = argv[++i];
            if (s == "game" || s == "single") cfg.session = SessionMode::Single;
            else if (s == "series") cfg.session = SessionMode::Series;
            else if (s == "tournament" || s == "st") cfg.session = SessionMode::StrategyTournament;
            else throw std::invalid_argument("Unknown --session: " + s);
        }
        else if (arg == "--wins" && i + 1 < argc) cfg.target_wins = std::stoi(argv[++i]);
        else if (arg == "--games" && i + 1 < argc) cfg.tourney_games = std::stoi(argv[++i]);
        else if (arg == "--mode" && i + 1 < argc) apply_mode(cfg, argv[++i]);
        else if (arg == "--deploy1" && i + 1 < argc) cfg.p1_deploy = parse_deploy(argv[++i]);
        else if (arg == "--deploy2" && i + 1 < argc) {
            DeployMode d = parse_deploy(argv[++i]);
            cfg.p2_deploy = (cfg.mode == GameMode::PvE) ? DeployMode::Auto : d;
        }
        else if (arg == "--ai1" && i + 1 < argc) cfg.bot1_diff = parse_diff(argv[++i]);
        else if (arg == "--ai2" && i + 1 < argc) cfg.bot2_diff = parse_diff(argv[++i]);
        else if (arg == "--style" && i + 1 < argc) {
            std::string st = argv[++i];
            if (st == "classic") cfg.msg_style = MsgStyle::Classic;
            else if (st == "rules") cfg.msg_style = MsgStyle::Rules;
            else if (st == "polite") cfg.msg_style = MsgStyle::Polite;
            else if (st == "commentator" || st == "debug") { need_auth = true; cfg.msg_style = MsgStyle::Commentator; }
            else throw std::invalid_argument("Unknown --style: " + st);
        }
        else if (arg == "--first" && i + 1 < argc) {
            std::string f = argv[++i];
            if (f == "p1") cfg.first_turn = FirstTurnRule::Player1;
            else if (f == "p2") cfg.first_turn = FirstTurnRule::Player2;
            else if (f == "random") cfg.first_turn = FirstTurnRule::Random;
            else if (f == "ask") cfg.first_turn = FirstTurnRule::Ask;
            else throw std::invalid_argument("Unknown --first: " + f);
        }
        else if (arg == "--turn-rule" && i + 1 < argc) {
            std::string tr = argv[++i];
            if (tr == "alt") cfg.series_turn = SeriesTurnRule::Alternate;
            else if (tr == "winner") cfg.series_turn = SeriesTurnRule::Winner;
            else if (tr == "fixed") cfg.series_turn = SeriesTurnRule::Fixed;
            else throw std::invalid_argument("Unknown --turn-rule: " + tr);
        }
        else if (arg == "--size" && i + 1 < argc) {
            std::string sz = argv[++i];
            auto p = sz.find('x');
            if (p == std::string::npos) throw std::invalid_argument("Use WxH");
            cfg.w = std::stoi(sz.substr(0, p));
            cfg.h = std::stoi(sz.substr(p + 1));
        }
        else pos.push_back(arg);
    }

    if (need_auth && cfg.mode != GameMode::EvE) check_pwd();

    size_t idx = 0;
    if (idx < pos.size()) {
        if (pos[idx] == "menu") return ConsoleMenu::build_cfg(false);
        if (pos[idx] == "series") {
            cfg.session = SessionMode::Series;
            ++idx;
            if (idx < pos.size() && std::isdigit(static_cast<unsigned char>(pos[idx][0]))) cfg.target_wins = std::stoi(pos[idx++]);
        }
        else if (pos[idx] == "strategy-tournament" || pos[idx] == "st") {
            cfg.session = SessionMode::StrategyTournament;
            ++idx;
            if (idx < pos.size() && std::isdigit(static_cast<unsigned char>(pos[idx][0]))) cfg.tourney_games = std::stoi(pos[idx++]);
            return cfg;
        }
    }
    if (idx < pos.size()) apply_mode(cfg, pos[idx++]);
    if (idx < pos.size()) cfg.p1_deploy = parse_deploy(pos[idx++]);
    if (idx < pos.size()) cfg.p2_deploy = (cfg.mode == GameMode::PvE) ? DeployMode::Auto : parse_deploy(pos[idx++]);

    if (!lang_set && cfg.session != SessionMode::StrategyTournament && cfg.mode != GameMode::EvE) {
        prompt_quick_lang(cfg);
    }
    return cfg;
}
