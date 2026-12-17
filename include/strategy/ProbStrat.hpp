#pragma once
#include <random>
#include <vector>
#include "strategy/IStrategy.hpp"
#include "model/Fleet.hpp"


class ProbStrat : public IStrategy {
private:
    FleetCfg cfg_;
    bool diag_;
    mutable std::mt19937 rng_;

public:
    ProbStrat(const FleetCfg& cfg, bool diag = false);
    Point next_shot(const BoardSnapshot& view) override;
};
