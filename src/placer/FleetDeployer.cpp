#include "placer/FleetDeployer.hpp"
#include <stdexcept>
#include <iterator>
#include <algorithm>
#include <utility>

namespace {
std::string fmt_pt(Point p) {
    return std::string(1, static_cast<char>('A' + (p.x % 26))) + std::to_string(p.y + 1);
}
}

FleetDeployer::FleetDeployer(const ShipPlacer& placer, bool diag)
    : placer_(placer), diag_(diag) {}

AutoDeployer::AutoDeployer(const ShipPlacer& placer, DeployStyle style, bool diag)
    : FleetDeployer(placer, diag), style_(style), rng_(std::random_device{}()) {}

/*
   calc_score -- весовая оценка позиции под выбранную тактику
   bt_deploy -- обычный бэктрекинг с откатом при тупике
   deploy -- сортирует флот от длинных к коротким и запускает поиск
*/
int AutoDeployer::calc_score(const Board& b, const Ship& s) const {
    if (style_ == DeployStyle::Random) return 1;

    int w = b.get_w(), h = b.get_h(), sc = 1;
    for (const Point& c : s.get_cells()) {
        if (style_ == DeployStyle::EdgeDefense) {
            // крупные прижимаем к краям чтобы урезать ореол 1-2 палуб прячем в центр
            if (s.get_len() >= 3) {
                if (c.x == 0 || c.x == w - 1 || c.y == 0 || c.y == h - 1) sc += 15;
            }
            else if (c.x > 1 && c.x < w - 2 && c.y > 1 && c.y < h - 2) sc += 8;
        }
        else if (style_ == DeployStyle::Cluster && c.x < w / 2) sc += 12;
    }
    return sc;
}

bool AutoDeployer::bt_deploy(Board& b, Fleet& fl, const ShipList& list, size_t idx) const {
    if (idx >= list.size()) return true;

    int len = list[idx].first, id = list[idx].second;
    int max_or = diag_ ? 3 : 1;

    struct Cand { Ship s; int w; };
    std::vector<Cand> valid;

    for (int y = 0; y < b.get_h(); ++y) {
        for (int x = 0; x < b.get_w(); ++x) {
            for (int o = 0; o <= max_or; ++o) {
                if (len == 1 && o > 0) break; // 1-палуб крутить смысла нет
                Ship s(id, Point{x, y}, len, static_cast<Orientation>(o));
                if (placer_.can_place(b, s)) valid.push_back(Cand{s, calc_score(b, s)});
            }
        }
    }

    while (!valid.empty()) {
        std::vector<int> weights;
        for (const auto& c : valid) weights.push_back(c.w);

        std::discrete_distribution<size_t> dist(weights.begin(), weights.end());
        size_t pos = dist(rng_);
        Ship picked = valid[pos].s;
        valid.erase(valid.begin() + static_cast<ptrdiff_t>(pos));

        placer_.try_place(b, picked);
        fl.reg_ship(picked);
        if (bt_deploy(b, fl, list, idx + 1)) return true;

        // дальше тупик -- откатываем ход
        placer_.remove(b, picked);
        fl.unreg_ship(id);
    }
    return false;
}

void AutoDeployer::deploy(Board& b, Fleet& fl) {
    std::multimap<int, int> pool = fl.get_unplaced();
    ShipList ord;
    // начинаем с длинных кораблей у них меньше всего свободных мест
    for (auto it = pool.rbegin(); it != pool.rend(); ++it) ord.emplace_back(it->first, it->second);

    if (!bt_deploy(b, fl, ord, 0)) {
        throw std::runtime_error("Cannot deploy fleet: board is too small");
    }
}

ManualDeployer::ManualDeployer(const ShipPlacer& placer, int p_id,
                               PlaceProvider prov, IGameView& view, bool diag, bool allow_rm)
    : FleetDeployer(placer, diag), p_id_(p_id), prov_(std::move(prov)), view_(view), allow_rm_(allow_rm) {}

DeploySnapshot ManualDeployer::make_snap(const Board& b, const PoolMap& pool) const {
    DeploySnapshot snap;
    snap.p_id = p_id_;
    snap.diag = diag_;
    snap.can_undo = allow_rm_ && !hist_.empty();
    snap.allow_rm = allow_rm_;
    snap.sel_len = sel_len_;
    snap.board.title = "P" + std::to_string(p_id_);
    snap.board.w = b.get_w();
    snap.board.h = b.get_h();
    snap.board.cells.assign(b.get_h(), std::vector<CellState>(b.get_w(), CellState::Empty));

    for (int y = 0; y < b.get_h(); ++y)
        for (int x = 0; x < b.get_w(); ++x)
            snap.board.cells[y][x] = b.show_cell(Point{x, y});

    for (const auto& [len, id] : pool) snap.rem_by_len[len]++;
    return snap;
}

void ManualDeployer::deploy(Board& b, Fleet& fl) {
    PoolMap pool = fl.get_unplaced();

    while (!pool.empty()) {
        if (pool.find(sel_len_) == pool.end()) sel_len_ = std::prev(pool.end())->first;
        view_.on_deploy_upd(make_snap(b, pool));
        DeployCommand cmd = prov_(sel_len_, diag_, allow_rm_ && !hist_.empty(), allow_rm_);

        if (cmd.type == DeployCommandType::AutoFinish) {
            AutoDeployer filler(placer_, DeployStyle::Random, diag_);
            filler.deploy(b, fl);
            pool.clear();
            view_.on_event(GameEvent{GameEventType::ShipAutoFinished, p_id_});
            break;
        }

        if (cmd.type == DeployCommandType::SelectLength) {
            if (pool.find(cmd.len) != pool.end()) {
                sel_len_ = cmd.len;
                view_.on_event(GameEvent{GameEventType::ShipLengthSelected, p_id_, "", cmd.len});
            }
            else {
                view_.on_event(GameEvent{GameEventType::NoLengthLeft, p_id_, "", cmd.len});
            }
            continue;
        }

        if (cmd.type == DeployCommandType::RemoveAt) {
            if (!allow_rm_) {
                view_.on_event(GameEvent{GameEventType::InvalidDeployCoords, p_id_, "REMOVE_DISABLED"});
                continue;
            }
            if (!b.is_valid_pt(cmd.pt) || b.show_cell(cmd.pt) != CellState::Ship) {
                view_.on_event(GameEvent{GameEventType::NoShipAtCell, p_id_, fmt_pt(cmd.pt)});
                continue;
            }

            int id = b.get_ship_id(cmd.pt);
            const Ship& target = fl.get_ship(id);
            int len = target.get_len();
            placer_.remove(b, target);
            fl.unreg_ship(id);
            pool.emplace(len, id);
            hist_.erase(std::remove_if(hist_.begin(), hist_.end(),
                                       [id](const Ship& s) { return s.get_id() == id; }), hist_.end());
            sel_len_ = len;
            view_.on_event(GameEvent{GameEventType::ShipRemoved, p_id_, fmt_pt(cmd.pt), len});
            continue;
        }

        if (cmd.type == DeployCommandType::Undo) {
            if (!allow_rm_) continue;
            if (!hist_.empty()) {
                Ship last = hist_.back();
                hist_.pop_back();
                placer_.remove(b, last);
                fl.unreg_ship(last.get_id());
                pool.emplace(last.get_len(), last.get_id());
                sel_len_ = last.get_len();
                view_.on_event(GameEvent{GameEventType::ShipUndone, p_id_});
            }
            continue;
        }

        auto it = pool.find(sel_len_);
        Ship cand(it->second, cmd.pt, sel_len_, cmd.orient);
        if (placer_.try_place(b, cand)) {
            fl.reg_ship(cand);
            hist_.push_back(cand);
            pool.erase(it);
            view_.on_event(GameEvent{GameEventType::ShipPlaced, p_id_, fmt_pt(cmd.pt)});
        }
        else {
            view_.on_event(GameEvent{GameEventType::InvalidDeployCoords, p_id_, fmt_pt(cmd.pt)});
        }
    }
}
