#pragma once
#include <string>
#include <stdexcept>
#include "model/Fleet.hpp"

enum class Lang { Ru, En, Both };
enum class GameMode { PvP, PvE, EvE };
enum class SessionMode { Single, Series, StrategyTournament };
enum class FirstTurnRule { Player1, Player2, Random, Ask };
enum class SeriesTurnRule { Fixed, Alternate, Winner };
enum class DeployMode { Manual, Auto };
enum class DeployStyle { Random, EdgeDefense, Cluster };
enum class BotDifficulty { Easy, Medium, Hard };
enum class MsgStyle { Classic, Rules, Polite, Commentator };

struct PlayerId {
    std::string name = "Игрок 1";
    std::string gen = "флота Игрока 1";
    std::string title = "Игрок 1";
};

struct GameCfg {
    static constexpr int MIN_SIZE = 5;
    static constexpr int MAX_SIZE = 26;
    static constexpr int MAX_WINS = 100;
    static constexpr int MAX_TOURNEY_GAMES = 10000;
    static constexpr int MAX_DELAY_MS = 10000;

    Lang lang = Lang::Ru;
    SessionMode session = SessionMode::Single;
    GameMode mode = GameMode::PvE;
    int target_wins = 3;
    int tourney_games = 200;

    FirstTurnRule first_turn = FirstTurnRule::Player1;
    SeriesTurnRule series_turn = SeriesTurnRule::Alternate;
    MsgStyle msg_style = MsgStyle::Classic;

    PlayerId p1{"Вы", "Вашего флота", "Вы"};
    PlayerId p2{"Ваш противник", "флота противника", "Ваш противник"};

    DeployMode p1_deploy = DeployMode::Manual;
    DeployMode p2_deploy = DeployMode::Auto;
    DeployStyle deploy1 = DeployStyle::Random;
    DeployStyle deploy2 = DeployStyle::EdgeDefense;

    BotDifficulty bot1_diff = BotDifficulty::Hard;
    BotDifficulty bot2_diff = BotDifficulty::Hard;

    int w = 10;
    int h = 10;
    FleetCfg fleet = {{{4, 1}, {3, 2}, {2, 3}, {1, 4}}};

    bool strict = true;
    bool diag = false;
    bool auto_halo = true;
    bool allow_rm = true;
    bool reveal_all = false;

    bool show_rules = false;
    int delay_ms = 600;
    bool file_log = true;
    std::string log_path = "battle.log";
    std::string pvp_path = "pvp_board.txt";

    void validate() const {
        if (w < MIN_SIZE || w > MAX_SIZE || h < MIN_SIZE || h > MAX_SIZE) {
            throw std::invalid_argument("Board size out of range (" + std::to_string(MIN_SIZE) + ".." + std::to_string(MAX_SIZE) + ")");
        }
        if (target_wins < 1 || target_wins > MAX_WINS) {
            throw std::invalid_argument("Wins out of range");
        }
        if (tourney_games < 1 || tourney_games > MAX_TOURNEY_GAMES) {
            throw std::invalid_argument("Tournament games out of range");
        }
        if (delay_ms < 0 || delay_ms > MAX_DELAY_MS) {
            throw std::invalid_argument("Delay out of range");
        }

        int cells = 0, ships = 0, max_len = 0;
        for (const auto& [len, cnt] : fleet.by_len) {
            if (len <= 0 || cnt < 0) throw std::invalid_argument("Bad fleet config");
            if (cnt > 0) {
                cells += len*cnt;
                ships += cnt;
                if (len > max_len) max_len = len;
            }
        }
        if (ships == 0) throw std::invalid_argument("Empty fleet");
        int max_dim = (w > h) ? w : h;
        if (max_len > max_dim) throw std::invalid_argument("Ship too long for board");

        int area = w * h;
        if (cells > (strict ? area / 2 : area)) {
            throw std::invalid_argument("Fleet too large for board");
        }
    }
};
