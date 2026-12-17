#pragma once
#include "model/Board.hpp"
#include "model/Ship.hpp"

class ShipPlacer
{
protected:
    // rad=1 строгие правила с зазором rad=0 можно вплотную
    PlacementInfo check_place(const Board& b, const Ship& s, int rad = 0) const;
    bool put_ship(Board& b, const Ship& s) const;
    void del_ship(Board& b, const Ship& s) const;

public:
    virtual ~ShipPlacer() = default;

    virtual bool can_place(const Board& b, const Ship& s) const;

    bool try_place(Board& b, const Ship& s) const;
    void remove(Board& b, const Ship& s) const;
};

// lsp и ocp -- подменяем правила касания без правки ядра и доски
class LooseShipPlacer : public ShipPlacer
{
public:
    bool can_place(const Board& b, const Ship& s) const override;
};
