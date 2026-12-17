#include "view/HelpDict.hpp"

RuHelpDict::RuHelpDict() {
    basic =
        "Использование: ./battleship [опции]\n"
        "  --menu / -m                         Интерактивный мастер настройки\n"
        "  --lang <ru|en|both>                 Язык вывода (ru, en, both)\n"
        "  --session <game|series|tournament>  Тип сессии (по умолч. game)\n"
        "  --wins <N> / --games <N>            Побед в серии (3) / игр в турнире (200)\n"
        "  --mode <pvp|pve|eve>                Участники (в pvp поля в pvp_board.txt)\n"
        "  --deploy1 / --deploy2 <manual|auto> Расстановка 1-го и 2-го игрока\n"
        "  --ai1 / --ai2 <easy|medium|hard>    Сложность ботов\n"
        "  --style <classic|rules|polite>      Стиль сообщений\n"
        "  --first <p1|p2|random|ask>          Кто ходит первым в 1-м матче\n"
        "  --turn-rule <alt|winner|fixed>      Правило 1-го хода в серии\n"
        "  --rules / --no-halo / --no-remove / --diag / --loose / --size <WxH>\n";
    adv =
        "\n--- [ADMIN / DEBUG (++) ОПЦИИ] ---\n"
        "  --menu++ / menu++                   Расширенный мастер настройки\n"
        "  --style commentator                 Комментатор движка (логи под капотом)\n"
        "  --reveal                            Рентген (показать все корабли)\n"
        "  --delay <ms>                        Пауза между ходами в мс (0..10000)\n"
        "  --log <path> / --no-log             Путь к лог-файлу или отключение лога\n";
}

EnHelpDict::EnHelpDict() {
    basic =
        "Usage: ./battleship [options]\n"
        "  --menu / -m                         Interactive setup wizard\n"
        "  --lang <ru|en|both>                 Output language (ru, en, both)\n"
        "  --session <game|series|tournament>  Session type (default: game)\n"
        "  --wins <N> / --games <N>            Series wins (3) / tournament games (200)\n"
        "  --mode <pvp|pve|eve>                Players (in pvp boards go to pvp_board.txt)\n"
        "  --deploy1 / --deploy2 <manual|auto> Fleet deployment for P1 and P2\n"
        "  --ai1 / --ai2 <easy|medium|hard>    Bot AI difficulty\n"
        "  --style <classic|rules|polite>      Message style\n"
        "  --first <p1|p2|random|ask>          Who starts the 1st match\n"
        "  --turn-rule <alt|winner|fixed>      Starter rule in series\n"
        "  --rules / --no-halo / --no-remove / --diag / --loose / --size <WxH>\n";
    adv =
        "\n--- [ADMIN / DEBUG (++) OPTIONS] ---\n"
        "  --menu++ / menu++                   Advanced setup wizard\n"
        "  --style commentator                 Engine commentator (under-the-hood logs)\n"
        "  --reveal                            X-Ray (reveal all ships)\n"
        "  --delay <ms>                        Turn delay in ms (0..10000)\n"
        "  --log <path> / --no-log             Log file path or disable logging\n";
}

DualHelpDict::DualHelpDict(const HelpDict& a, const HelpDict& b) {
    basic = a.basic + "\n" + b.basic;
    adv = a.adv + b.adv;
}
