#pragma once
#include <vector>
#include <string>
#include <map>
#include <optional>
#include "core/Types.hpp"
#include "view/MsgFormatter.hpp"

/* dto структуры -- передаем наружу срезы данных без прямого доступа к Board и Fleet */
struct BoardSnapshot {
    std::string title;
    int w = 0;
    int h = 0;
    std::vector<std::vector<CellState>> cells; // отфильтрованная сетка с учетом тумана войны
    int alive = 0; // сколько кораблей на плаву
    int total = 0;
};

struct GameSnapshot {
    int turn = 1;
    int active_p = 1; // кто ходит следующим 1 или 2
    BoardSnapshot b1;
    BoardSnapshot b2;
    std::optional<Point> last_shot; // коорд последнего выстрела для подсветки
    int last_owner = 0; // по чьей доске стреляли
    std::optional<GameEvent> last_ev;
};

struct DeploySnapshot {
    int p_id = 1;
    BoardSnapshot board;
    std::map<int, int> rem_by_len; // сколько кораблей какой длины осталось поставить
    int sel_len = 0; // текущая выбранная длина
    bool diag = false;
    bool can_undo = false;
    bool allow_rm = true;
};

enum class DeployCommandType {
    Place,
    SelectLength,
    RemoveAt,
    Undo,
    AutoFinish
};

struct DeployCommand {
    DeployCommandType type = DeployCommandType::Place;
    Point pt{0, 0};
    Orientation orient = Orientation::Horizontal;
    int len = 0;
};

struct StrategyStats {
    std::string name;
    int games = 0;
    int wins = 0;
    double win_rate = 0.0;
    double avg_turns = 0.0; // среднее число ходов до победы
};

struct TournamentReport {
    int games_per_pair = 0;
    int w = 10;
    int h = 10;
    bool diag = false;
    bool strict = true;
    std::vector<StrategyStats> standings;
    std::vector<std::vector<int>> h2h_wins; // матрица личных встреч i против j
};
