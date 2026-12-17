#pragma once
#include <string>
#include <array>
#include <memory>
#include "core/Types.hpp"

enum class GameEventType {
    DeployPhaseStart = 0,
    ShipPlaced,
    ShipRemoved,
    ShipUndone,
    ShipAutoFinished,
    ShipLengthSelected,
    InvalidDeployCoords,
    NoShipAtCell,
    NoLengthLeft,
    BattleStart,
    ShotInvalid,
    ShotAlreadyDone,
    ShotMiss,
    ShotHit,
    ShotKilled,
    SeriesStart,
    SeriesMatchHeader,
    SeriesChampion,
    RulesSummary,
    Count
};

struct GameEvent {
    GameEventType type;
    int p_id = 0;
    std::string coord;
    int val1 = 0; // универсальный числовой параметр длина счет и тп
    int val2 = 0;
    bool flag = false; // доп флаг например строгие правила или авто-ореол
    std::string actor;
    std::string genitive;
};


// srp -- отделили словари данных от логики подстановки
class MsgDict {
public:
    static constexpr size_t N = static_cast<size_t>(GameEventType::Count);
    using Table = std::array<std::string, N>;

protected:
    Table msgs_;
    bool en_ = false;

public:
    virtual ~MsgDict() = default;
    bool is_en() const { return en_; }
    const std::string& get(GameEventType t) const { return msgs_[static_cast<size_t>(t)]; }
};

class RuDict : public MsgDict {
public:
    RuDict();
};

class EnDict : public MsgDict {
public:
    EnDict();
};

class PoliteRuDict : public RuDict {
public:
    PoliteRuDict();
};

class PoliteEnDict : public EnDict {
public:
    PoliteEnDict();
};



class MsgFormatter {
public:
    virtual ~MsgFormatter() = default;
    virtual std::string fmt(const GameEvent& ev) const = 0;
};


class BaseFormatter : public MsgFormatter {
protected:
    std::shared_ptr<MsgDict> dict_;

    static void rep_all(std::string& s, const std::string& from, const std::string& to);
    std::string apply_vars(std::string tpl, const GameEvent& ev) const;

public:
    explicit BaseFormatter(std::shared_ptr<MsgDict> dict);
    std::string fmt(const GameEvent& ev) const override;
};


class RulesFormatter : public BaseFormatter {
public:
    using BaseFormatter::BaseFormatter;
    std::string fmt(const GameEvent& ev) const override;
};


class DebugFormatter : public BaseFormatter {
public:
    using BaseFormatter::BaseFormatter;
    std::string fmt(const GameEvent& ev) const override;
};


class DualFormatter : public MsgFormatter {
private:
    std::shared_ptr<MsgFormatter> ru_;
    std::shared_ptr<MsgFormatter> en_;

public:
    DualFormatter(std::shared_ptr<MsgFormatter> ru, std::shared_ptr<MsgFormatter> en);
    std::string fmt(const GameEvent& ev) const override;
};
