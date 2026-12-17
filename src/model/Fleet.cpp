#include "model/Fleet.hpp"
#include <stdexcept>


Fleet::Fleet(const FleetCfg& cfg)
    : total_(0), alive_(0), dead_(0) {
    int next_id = 1;

    for (const auto& [len, cnt] : cfg.by_len) {
        if (len <= 0 || cnt < 0) {
            throw std::invalid_argument("Invalid fleet configuration");
        }

        for (int i = 0; i < cnt; ++i) {
            lens_.emplace(next_id++, len);
            ++total_;
            ++alive_;
        }
    }
}

Fleet Fleet::make_classic() {
    return Fleet(FleetCfg{{{4, 1}, {3, 2}, {2, 3}, {1, 4}}});
}

Fleet Fleet::make_custom(const FleetCfg& cfg) {
    return Fleet(cfg);
}



void Fleet::reg_ship(const Ship& ship) {
    ships_.insert_or_assign(ship.get_id(), ship);
}

void Fleet::unreg_ship(int id) {
    ships_.erase(id);
}

ShotResult Fleet::reg_hit(int id) {
    auto it = ships_.find(id);
    if (it == ships_.end()) {
        return ShotResult::Invalid;
    }

    Ship& s = it->second;
    if (s.is_killed()) {
        return ShotResult::AlreadyShot;
    }

    s.take_hit();
    if (s.is_killed()) {
        --alive_;
        ++dead_;
        return ShotResult::Killed;
    }

    return ShotResult::Hit;
}



ShipStatus Fleet::get_ship_stat(int id) const {
    const Ship& s = get_ship(id);
    if (s.is_killed()) {
        return ShipStatus::Dead;
    }
    if (s.get_hits() > 0) {
        return ShipStatus::Damaged;
    }
    return ShipStatus::Alive;
}

const Ship& Fleet::get_ship(int id) const {
    auto it = ships_.find(id);
    if (it == ships_.end()) {
        throw std::out_of_range("Ship ID not found in fleet");
    }
    return it->second;
}

const Fleet::ShipMap& Fleet::get_ships() const {
    return ships_;
}

std::multimap<int, int> Fleet::get_unplaced() const {
    std::multimap<int, int> res;
    for (const auto& [id, len] : lens_) {
        if (ships_.find(id) == ships_.end()) {
            res.emplace(len, id);
        }
    }
    return res;
}



int Fleet::get_total() const { return total_; }
int Fleet::get_alive() const { return alive_; }
int Fleet::get_dead() const { return dead_; }
bool Fleet::is_defeated() const { return alive_ == 0; }
