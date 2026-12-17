#pragma once
#include <map>
#include <vector>
#include <random>
#include <functional>
#include "model/Board.hpp"
#include "model/Fleet.hpp"
#include "model/Ship.hpp"
#include "placer/ShipPlacer.hpp"
#include "core/GameCfg.hpp"
#include "view/IGameView.hpp"

using PlaceProvider = std::function<DeployCommand(int sel_len, bool diag, bool can_undo, bool allow_rm)>;


class FleetDeployer {
protected:
    const ShipPlacer& placer_;
    bool diag_;

public:
    FleetDeployer(const ShipPlacer& placer, bool diag = false);
    virtual ~FleetDeployer() = default;
    virtual void deploy(Board& b, Fleet& fl) = 0;
};


class AutoDeployer : public FleetDeployer {
public:
    using ShipList = std::vector<std::pair<int, int>>;

private:
    DeployStyle style_;
    mutable std::mt19937 rng_;

    int calc_score(const Board& b, const Ship& s) const;
    bool bt_deploy(Board& b, Fleet& fl, const ShipList& list, size_t idx) const;

public:
    AutoDeployer(const ShipPlacer& placer, DeployStyle style = DeployStyle::Random, bool diag = false);
    void deploy(Board& b, Fleet& fl) override;
};


class ManualDeployer : public FleetDeployer {
public:
    using PoolMap = std::multimap<int, int>;

private:
    int p_id_;
    PlaceProvider prov_;
    IGameView& view_;
    bool allow_rm_;
    std::vector<Ship> hist_;
    int sel_len_ = 0;

    DeploySnapshot make_snap(const Board& b, const PoolMap& pool) const;

public:
    ManualDeployer(const ShipPlacer& placer, int p_id, PlaceProvider prov,
                   IGameView& view, bool diag = false, bool allow_rm = true);
    void deploy(Board& b, Fleet& fl) override;
};
