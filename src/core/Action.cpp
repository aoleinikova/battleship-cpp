#include "core/Action.hpp"
#include "placer/ShipPlacer.hpp"
#include <memory>
#include <utility>

ShootAction::ShootAction(Point target, bool auto_halo)
    : target_(target), auto_halo_(auto_halo) {}

ShotResult ShootAction::exec(Board& b, Fleet& fl) {
    ShotResult res = b.shot(target_);
    if (res != ShotResult::Hit) return res;

    int id = b.get_ship_id(target_);
    ShotResult fl_res = fl.reg_hit(id);

    // если корабль потоплен и включен авто-ореол -- проставляем промахи вокруг всех палуб
    if (fl_res == ShotResult::Killed && auto_halo_) {
        const Ship& s = fl.get_ship(id);
        for (const Point& c : s.get_cells()) {
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    b.mark_miss(Point{c.x + dx, c.y + dy});
                }
            }
        }
    }
    return fl_res;
}

DeployAction::DeployAction(int p_id, bool is_auto, DeployStyle style, bool strict,
                           bool diag, bool allow_rm, PlaceProvider prov, IGameView& view)
    : p_id_(p_id), is_auto_(is_auto), style_(style), strict_(strict),
      diag_(diag), allow_rm_(allow_rm), prov_(std::move(prov)), view_(view) {}

void DeployAction::exec(Board& b, Fleet& fl) const {
    std::unique_ptr<ShipPlacer> placer = strict_ ? std::make_unique<ShipPlacer>() : std::make_unique<LooseShipPlacer>();
    std::unique_ptr<FleetDeployer> dep;

    if (is_auto_) dep = std::make_unique<AutoDeployer>(*placer, style_, diag_);
    else dep = std::make_unique<ManualDeployer>(*placer, p_id_, prov_, view_, diag_, allow_rm_);

    dep->deploy(b, fl);
}
