#include "view/ConsoleMenu.hpp"
#include <iostream>
#include <cctype>
#include <stdexcept>

namespace {
bool ask_yn(const std::string& prompt, bool def_val, bool en) {
    while (true) {
        std::cout << prompt << (def_val ? " [Y/n]: " : " [y/N]: ");
        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) throw std::runtime_error("Input stream closed");
            std::cin.clear();
            continue;
        }
        if (line.empty()) return def_val;
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(line[0])));
        if (c == 'y') return true;
        if (c == 'n') return false;
        std::cout << (en ? "Enter y or n.\n" : "Введите y или n.\n");
    }
}

int ask_num(const std::string& prompt, int min_v, int max_v, int def_v, bool en) {
    while (true) {
        std::cout << prompt << " [" << def_v << "]: ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) throw std::runtime_error("Input stream closed");
            std::cin.clear();
            continue;
        }
        if (line.empty()) return def_v;
        try {
            int val = std::stoi(line);
            if (val >= min_v && val <= max_v) return val;
        }
        catch (...) {}
        std::cout << (en ? "Range: " : "Диапазон: ") << min_v << ".." << max_v << "\n";
    }
}
}


GameCfg ConsoleMenu::build_cfg(bool adv) {
    GameCfg cfg;
    std::cout << "\n==========================================\n"
              << (adv ? "   ADVANCED SETUP / РАСШИРЕННЫЙ МАСТЕР (++)\n"
                      : "   GAME SETUP / МАСТЕР НАСТРОЙКИ ИГРЫ\n")
              << "==========================================\n";

    int l_pick = ask_num("0. Language / Язык (1 - Русский, 2 - English, 3 - Both / Оба)", 1, 3, 1, false);
    cfg.lang = static_cast<Lang>(l_pick - 1);
    bool en = (cfg.lang == Lang::En);

    if (en) {
        cfg.p1 = {"You", "Your fleet", "You"};
        cfg.p2 = {"Opponent", "Opponent fleet", "Opponent"};
    }

    int sess = ask_num(en ? "1. Session (1 - Single, 2 - Series, 3 - Tournament)"
                          : "1. Тип сессии (1 - Обычная, 2 - Серия, 3 - Турнир стратегий)", 1, 3, 1, en);
    if (sess == 2) {
        cfg.session = SessionMode::Series;
        cfg.target_wins = ask_num(en ? "   Wins required?" : "   До скольких побед?", 1, GameCfg::MAX_WINS, 3, en);
    }
    else if (sess == 3) {
        cfg.session = SessionMode::StrategyTournament;
        cfg.tourney_games = ask_num(en ? "   Games per pair?" : "   Партий на пару?", 1, GameCfg::MAX_TOURNEY_GAMES, 200, en);
    }

    if (cfg.session != SessionMode::StrategyTournament) {
        int m = ask_num(en ? "2. Mode (1 - PvE, 2 - PvP, 3 - EvE)"
                           : "2. Участники (1 - Вы vs Бот, 2 - PvP, 3 - Бот vs Бот)", 1, 3, 1, en);
        if (m == 1) {
            cfg.mode = GameMode::PvE;
            cfg.p1_deploy = DeployMode::Manual;
            cfg.p2_deploy = DeployMode::Auto;
        }
        else if (m == 2) {
            cfg.mode = GameMode::PvP;
            cfg.p1_deploy = DeployMode::Manual;
            cfg.p2_deploy = DeployMode::Manual;
            cfg.p1 = en ? PlayerId{"Player 1", "Player 1", "Player 1"} : PlayerId{"Игрок 1", "флота Игрока 1", "Игрок 1"};
            cfg.p2 = en ? PlayerId{"Player 2", "Player 2", "Player 2"} : PlayerId{"Игрок 2", "флота Игрока 2", "Игрок 2"};
        }
        else {
            cfg.mode = GameMode::EvE;
            cfg.p1_deploy = DeployMode::Auto;
            cfg.p2_deploy = DeployMode::Auto;
            cfg.reveal_all = true;
            cfg.p1 = en ? PlayerId{"Bot 1", "Bot 1", "Bot 1"} : PlayerId{"Бот 1", "флота Бота 1", "Бот 1"};
            cfg.p2 = en ? PlayerId{"Bot 2", "Bot 2", "Bot 2"} : PlayerId{"Бот 2", "флота Бота 2", "Бот 2"};
        }

        if (cfg.mode == GameMode::EvE) {
            int d1 = ask_num(en ? "   Bot 1 diff (1-Easy, 2-Med, 3-Hard)" : "   Сложность Бота 1 (1-Easy, 2-Med, 3-Hard)", 1, 3, 3, en);
            cfg.bot1_diff = static_cast<BotDifficulty>(d1 - 1);
        }
        if (cfg.mode != GameMode::PvP) {
            int d2 = ask_num(en ? "   Bot 2 diff (1-Easy, 2-Med, 3-Hard)" : "   Сложность Бота 2 (1-Easy, 2-Med, 3-Hard)", 1, 3, 3, en);
            cfg.bot2_diff = static_cast<BotDifficulty>(d2 - 1);
        }

        if (cfg.mode == GameMode::PvE) {
            cfg.p1_deploy = ask_yn(en ? "3. Manual deploy?" : "3. Ручная расстановка?", true, en) ? DeployMode::Manual : DeployMode::Auto;
            cfg.p2_deploy = DeployMode::Auto;
        }
        else {
            cfg.p1_deploy = ask_yn(en ? "3. Manual deploy P1?" : "3. Ручная расстановка Игрок 1?", cfg.p1_deploy == DeployMode::Manual, en) ? DeployMode::Manual : DeployMode::Auto;
            cfg.p2_deploy = ask_yn(en ? "   Manual deploy P2?" : "   Ручная расстановка Игрок 2?", cfg.p2_deploy == DeployMode::Manual, en) ? DeployMode::Manual : DeployMode::Auto;
        }

        int ft = ask_num(en ? "4. First turn (1-P1, 2-P2, 3-Rnd, 4-Ask)" : "4. Первый ход (1-И1, 2-И2, 3-Случ, 4-Спросить)", 1, 4, 1, en);
        cfg.first_turn = static_cast<FirstTurnRule>(ft - 1);

        if (cfg.session == SessionMode::Series) {
            int tr = ask_num(en ? "   Series turn (1-Fixed, 2-Alt, 3-Winner)" : "   Ход в серии (1-Фикс, 2-Черед, 3-Победитель)", 1, 3, 2, en);
            cfg.series_turn = static_cast<SeriesTurnRule>(tr - 1);
        }
    }

    int st = ask_num(en ? "5. Style (1-Classic, 2-Rules, 3-Polite)" : "5. Стиль (1-Лаконичный, 2-Правила, 3-Вежливый)", 1, 3, 2, en);
    cfg.msg_style = static_cast<MsgStyle>(st - 1);
    cfg.show_rules = ask_yn(en ? "6. Show rules before game?" : "6. Показать сводку правил?", true, en);

    cfg.strict = ask_yn(en ? "7. Strict rules (no touch)?" : "7. Строгие правила?", true, en);
    if (cfg.strict) cfg.auto_halo = ask_yn(en ? "8. Auto-halo?" : "8. Авто-ореол?", true, en);
    cfg.diag = ask_yn(en ? "9. Diagonals?" : "9. Диагонали?", false, en);
    cfg.allow_rm = ask_yn(en ? "10. Allow remove/undo?" : "10. Удаление/отмена при расстановке?", true, en);

    if (ask_yn(en ? "11. Custom size?" : "11. Изменить размер поля?", false, en)) {
        cfg.w = ask_num(en ? "    Width" : "    Ширина", GameCfg::MIN_SIZE, GameCfg::MAX_SIZE, 10, en);
        cfg.h = ask_num(en ? "    Height" : "    Высота", GameCfg::MIN_SIZE, GameCfg::MAX_SIZE, 10, en);
    }


    if (adv) {
        std::cout << "\n--- [ADMIN / DEBUG (++)] ---\n";
        if (ask_yn(en ? "12. [++] Engine Commentator?" : "12. [++] Режим комментатора (логи движка)?", false, en)) {
            cfg.msg_style = MsgStyle::Commentator;
        }
        if (cfg.mode == GameMode::PvE) {
            cfg.reveal_all = ask_yn(en ? "13. [++] X-Ray?" : "13. [++] Рентген (показать корабли бота)?", false, en);
            if (ask_yn(en ? "    [++] Manual deploy bot?" : "    [++] Ручная расстановка за бота?", false, en)) {
                cfg.p2_deploy = DeployMode::Manual;
            }
            int ds = ask_num(en ? "14. [++] Bot tactic (1-Rnd, 2-Edge, 3-Cluster)" : "14. [++] Тактика бота (1-Случ, 2-Берег, 3-Кластер)", 1, 3, 2, en);
            cfg.deploy2 = static_cast<DeployStyle>(ds - 1);
        }
        cfg.delay_ms = ask_num(en ? "15. Delay (ms)" : "15. Пауза между ходами (мс)", 0, GameCfg::MAX_DELAY_MS, 600, en);

        cfg.file_log = ask_yn(en ? "16. File log?" : "16. Лог в файл?", true, en);
        if (cfg.file_log) {
            std::cout << (en ? "    Log path [" : "    Путь лога [") << cfg.log_path << "]: ";
            std::string log_in;
            if (std::getline(std::cin, log_in) && !log_in.empty()) cfg.log_path = log_in;
        }

        if (cfg.mode == GameMode::PvP) {
            if (ask_yn(en ? "17. Save PvP boards?" : "17. Сохранять поля PvP в файл?", true, en)) {
                std::cout << (en ? "    PvP path [" : "    Путь PvP [") << cfg.pvp_path << "]: ";
                std::string pvp_in;
                if (std::getline(std::cin, pvp_in) && !pvp_in.empty()) cfg.pvp_path = pvp_in;
            }
            else cfg.pvp_path.clear();
        }
    }

    std::cout << "==========================================\n\n";
    return cfg;
}
