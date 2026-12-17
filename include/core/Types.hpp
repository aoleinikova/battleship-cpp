#pragma once

struct Point
{
    int x = 0; // столбец 0..w-1
    int y = 0; // строка 0..h-1

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum class CellState {
    Empty,
    Ship,
    Miss,
    Hit
};

enum class Direction {
    Left, Right, Up, Down,
    Left_Up, Left_Down, Right_Up, Right_Down
};

// вектор сдвига от носовой клетки
enum class Orientation {
    Horizontal, // 1, 0
    Vertical, // 0, 1
    DiagonalDownRight, // 1, 1
    DiagonalUpRight // 1, -1 тк ноль сетки сверху слева
};

enum class ShotResult {
    Invalid,
    Miss,
    Hit,
    Killed,
    AlreadyShot
};

/* детали отказа при проверке расстановки */
struct PlacementInfo {
    bool out = false; // вылезли за границы сетки
    bool coll = false; // наехали на другой корабль
    bool rad = false; // заняты соседние клетки в радиусе r
};
