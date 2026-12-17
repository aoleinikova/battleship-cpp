#pragma once
#include <vector>
#include "core/Types.hpp"

class Ship
{
private:
    int id_; // сквозной номер корабля во флоте
    Point start_; // носовая клетка от которой считаем остальные
    int len_; // кол-во палуб
    Orientation orient_;
    int max_hits_;
    int hits_; // текущие попадания

public:
    Ship(int id, Point start, int len, Orientation orient);

    void take_hit();
    bool is_killed() const;

    // считаем коорд всех палуб на лету
    std::vector<Point> get_cells() const;

    int get_id() const;
    Point get_start() const;
    int get_len() const;
    Orientation get_orient() const;
    int get_hits() const;
    int get_max_hits() const;
};
