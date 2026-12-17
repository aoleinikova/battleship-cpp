#pragma once
#include <unordered_map>
#include <map>
#include "core/Types.hpp"
#include "model/Ship.hpp"

enum class ShipStatus {
    Alive,
    Damaged,
    Dead
};

struct FleetCfg {
    std::map<int, int> by_len; // длина -> кол-во кораблей
};

class Fleet
{
public:
    using ShipMap = std::unordered_map<int, Ship>;

private:
    std::unordered_map<int, int> lens_; // плановый ордер id -> длина до расстановки
    ShipMap ships_; // выставленные корабли храним целиком чтобы потом построить ореол
    int total_;
    int alive_;
    int dead_;

public:
    explicit Fleet(const FleetCfg& cfg);

    static Fleet make_classic();
    static Fleet make_custom(const FleetCfg& cfg);

    /*
       reg_ship / unreg_ship -- привязка и откат при расстановке
       reg_hit -- учет попаданий и перевод в Dead
       get_unplaced -- пул невыставленных кораблей для меню и автодеплоя
    */
    void reg_ship(const Ship& ship);
    void unreg_ship(int ship_id);
    ShotResult reg_hit(int ship_id);

    ShipStatus get_ship_stat(int ship_id) const;
    const Ship& get_ship(int ship_id) const;

    const ShipMap& get_ships() const;
    std::multimap<int, int> get_unplaced() const;

    int get_total() const;
    int get_alive() const;
    int get_dead() const;
    bool is_defeated() const;
};
