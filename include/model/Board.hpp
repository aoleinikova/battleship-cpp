#pragma once
#include <vector>
#include "core/Types.hpp"
#include "model/Ship.hpp"

class Renderer;
class ShipPlacer;

// srp -- доска только хранит сетку правила дистанции вынесены в ShipPlacer
class Board
{
public:
    using CellGrid = std::vector<std::vector<CellState>>;
    using IdGrid = std::vector<std::vector<int>>;

private:
    int w_;
    int h_;
    CellGrid grid_;
    IdGrid ids_; // привязка клеток к id кораблей 0 если пусто

    Board(int w, int h);

    // инкапсуляция -- закрываем прямой доступ к сетке для всех кроме расстановщика
    friend class Renderer;
    friend class ShipPlacer;

public:
    static Board make_classic();
    static Board make_square(int sz);
    static Board make_custom(int w, int h);

    ShotResult shot(Point p);
    void mark_miss(Point p);

    CellState show_cell(Point p) const;
    int get_ship_id(Point p) const;

    int get_w() const;
    int get_h() const;
    bool is_valid_pt(Point p) const;
};
