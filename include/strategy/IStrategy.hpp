#pragma once
#include "core/Types.hpp"
#include "view/GameSnapshot.hpp"

// паттерн стратегия и dip -- движок зависит от абстракции а не от конкретных ботов
class IStrategy {
public:
    virtual ~IStrategy() = default;
    virtual Point next_shot(const BoardSnapshot& view) = 0;
};
