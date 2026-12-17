#pragma once
#include <random>
#include "strategy/IStrategy.hpp"


class RandStrat : public IStrategy {
private:
    mutable std::mt19937 rng_;

public:
    RandStrat();
    Point next_shot(const BoardSnapshot& view) override;
};
