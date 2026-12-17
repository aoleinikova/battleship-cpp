#pragma once
#include "model/Board.hpp"
#include "model/Fleet.hpp"
#include "placer/FleetDeployer.hpp"
#include "view/IGameView.hpp"
#include "core/GameCfg.hpp"
#include "core/Types.hpp"

// паттерн команда -- инкапсулируем выстрел и расстановку в объекты
class Action {
public:
    virtual ~Action() = default;
    virtual ShotResult exec(Board& b, Fleet& fl) = 0;
};

class ShootAction : public Action {
private:
    Point target_;
    bool auto_halo_; // проставлять ли промахи вокруг убитого корабля

public:
    ShootAction(Point target, bool auto_halo = true);
    ShotResult exec(Board& b, Fleet& fl) override;
};

class DeployAction {
private:
    int p_id_;
    bool is_auto_;
    DeployStyle style_;
    bool strict_;
    bool diag_;
    bool allow_rm_;
    PlaceProvider prov_;
    IGameView& view_;

public:
    DeployAction(int p_id, bool is_auto, DeployStyle style, bool strict,
                 bool diag, bool allow_rm, PlaceProvider prov, IGameView& view);
    void exec(Board& b, Fleet& fl) const;
};
