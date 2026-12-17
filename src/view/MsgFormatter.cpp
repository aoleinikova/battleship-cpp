#include "view/MsgFormatter.hpp"

void BaseFormatter::rep_all(std::string& s, const std::string& from, const std::string& to) {
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != std::string::npos) {
        s.replace(pos, from.size(), to);
        pos += to.size();
    }
}

BaseFormatter::BaseFormatter(std::shared_ptr<MsgDict> dict) : dict_(std::move(dict)) {}


std::string BaseFormatter::apply_vars(std::string tpl, const GameEvent& ev) const {
    bool en = dict_->is_en();
    std::string act = ev.actor;

    if (act.empty()) {
        act = en ? ("Player " + std::to_string(ev.p_id)) : ("Игрок " + std::to_string(ev.p_id));
    }
    else if (en) {
        if (act == "Вы") act = "You";
        else if (act == "Ваш противник") act = "Opponent";
        else if (act == "Игрок 1") act = "Player 1";
        else if (act == "Игрок 2") act = "Player 2";
        else if (act == "Бот 1") act = "Bot 1";
        else if (act == "Бот 2") act = "Bot 2";
    }

    std::string gen = en ? act : (ev.genitive.empty() ? ("флота Игрока " + std::to_string(ev.p_id)) : ev.genitive);

    rep_all(tpl, "{id}", std::to_string(ev.p_id));
    rep_all(tpl, "{c}", ev.coord);
    rep_all(tpl, "{v}", std::to_string(ev.val1));
    rep_all(tpl, "{v1}", std::to_string(ev.val1));
    rep_all(tpl, "{v2}", std::to_string(ev.val2));
    rep_all(tpl, "{a}", act);
    rep_all(tpl, "{gen}", gen);

    if (ev.type == GameEventType::RulesSummary) {
        if (!en) {
            rep_all(tpl, "{gap}", ev.flag ? "минимум 1 клетка" : "вплотную");
            rep_all(tpl, "{ori}", ev.coord.find('D') != std::string::npos ? "гориз., верт. и диаг." : "гориз. и верт.");
            rep_all(tpl, "{halo}", ev.coord.find('H') != std::string::npos ? "ВКЛ" : "ВЫКЛ");
            rep_all(tpl, "{rm}", ev.coord.find('R') != std::string::npos ? "да (del / undo)" : "нет");
        }
        else {
            rep_all(tpl, "{gap}", ev.flag ? "1-cell gap" : "touching allowed");
            rep_all(tpl, "{ori}", ev.coord.find('D') != std::string::npos ? "horiz, vert, diag" : "horiz, vert");
            rep_all(tpl, "{halo}", ev.coord.find('H') != std::string::npos ? "ON" : "OFF");
            rep_all(tpl, "{rm}", ev.coord.find('R') != std::string::npos ? "yes (del / undo)" : "no");
        }
    }

    return tpl;
}

std::string BaseFormatter::fmt(const GameEvent& ev) const {
    return apply_vars(dict_->get(ev.type), ev);
}



std::string RulesFormatter::fmt(const GameEvent& ev) const {
    std::string out = BaseFormatter::fmt(ev);
    bool en = dict_->is_en();

    if (ev.type == GameEventType::DeployPhaseStart) {
        out += en ? (ev.flag ? " [Rule: 1-cell gap]" : " [Rule: can touch]")
                  : (ev.flag ? " [Правило: зазор 1 клетка]" : " [Правило: можно вплотную]");
    }
    else if (ev.type == GameEventType::ShotMiss) {
        out += en ? " (Turn passes)" : " (Ход переходит сопернику)";
    }
    else if (ev.type == GameEventType::ShotHit) {
        out += en ? " (Bonus shot)" : " (Бонусный выстрел)";
    }
    else if (ev.type == GameEventType::ShotKilled && ev.flag) {
        out += en ? " (Auto-halo marked)" : " (Ореол отмечен)";
    }
    return out;
}


std::string DebugFormatter::fmt(const GameEvent& ev) const {
    std::string out = BaseFormatter::fmt(ev);

    if (ev.type == GameEventType::DeployPhaseStart)
        return out + (ev.flag ? " [CORE: ShipPlacer rad=1]" : " [CORE: LooseShipPlacer rad=0]");
    if (ev.type == GameEventType::ShipPlaced)
        return out + " [CORE: Board::grid_ + Fleet::reg_ship]";
    if (ev.type == GameEventType::ShipRemoved)
        return out + " [CORE: ShipPlacer::remove + unreg_ship]";
    if (ev.type == GameEventType::ShipAutoFinished)
        return out + " [CORE: AutoDeployer::bt_deploy]";
    if (ev.type == GameEventType::ShotMiss)
        return out + " [CORE: Board::shot -> Miss, toggle turn]";
    if (ev.type == GameEventType::ShotHit)
        return out + " [CORE: Board::shot -> Hit, Fleet::reg_hit]";
    if (ev.type == GameEventType::ShotKilled)
        return out + " [CORE: Fleet -> Killed, alive_=" + std::to_string(ev.val1) + "]";

    return out + " [CORE: Event]";
}


DualFormatter::DualFormatter(std::shared_ptr<MsgFormatter> ru, std::shared_ptr<MsgFormatter> en)
    : ru_(std::move(ru)), en_(std::move(en)) {}

std::string DualFormatter::fmt(const GameEvent& ev) const {
    return ru_->fmt(ev) + "\n    " + en_->fmt(ev);
}
