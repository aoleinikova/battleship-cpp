#include "view/MsgFormatter.hpp"

RuDict::RuDict() {
    en_ = false;
    msgs_ = {{
        "--- Расстановка {gen} ---",
        "Корабль установлен ({c}).",
        "Корабль ({v}-палубный) удален.",
        "Последний корабль убран.",
        "Оставшиеся корабли расставлены авто.",
        "Выбран корабль длиной {v}.",
        "Нельзя поставить корабль в {c}.",
        "В клетке {c} нет корабля.",
        "Кораблей длиной {v} не осталось.",
        "Бой начался! Первым ходит: {a}.",
        "Неверные координаты ({c}).",
        "Сюда уже стреляли ({c}).",
        "{a} -> {c}: МИМО!",
        "{a} -> {c}: ПОПАЛ! Бонусный ход!",
        "{a} -> {c}: УБИТ! Осталось кораблей: {v}",
        "=== СЕРИЯ ДО {v} ПОБЕД ===",
        "\n>>> МАТЧ #{id} | Счет: [{v1} : {v2}] <<<",
        "\n=== ЧЕМПИОН СЕРИИ: {a} ({v1}:{v2}) ===",
        "\n=== ПРАВИЛА ===\n  Поле: {v1}x{v2} | Зазор: {gap} | Ориент.: {ori} | Ореол: {halo} | Отмена: {rm}\n===============\n"
    }};
}

PoliteRuDict::PoliteRuDict() {
    msgs_[static_cast<size_t>(GameEventType::DeployPhaseStart)]    = "--- Пожалуйста, расставьте корабли ({gen}) ---";
    msgs_[static_cast<size_t>(GameEventType::ShipPlaced)]          = "Отлично, корабль размещен в {c}.";
    msgs_[static_cast<size_t>(GameEventType::InvalidDeployCoords)] = "К сожалению, поставить корабль в {c} нельзя.";
    msgs_[static_cast<size_t>(GameEventType::ShotMiss)]            = "{a} стреляет в {c}: увы, мимо.";
    msgs_[static_cast<size_t>(GameEventType::ShotHit)]             = "{a} стреляет в {c}: прекрасное попадание! Ваш ход.";
    msgs_[static_cast<size_t>(GameEventType::ShotKilled)]          = "{a} стреляет в {c}: корабль потоплен! Осталось: {v}.";
}



EnDict::EnDict() {
    en_ = true;
    msgs_ = {{
        "--- Fleet deploy: {a} ---",
        "Ship placed at {c}.",
        "Ship (len {v}) removed.",
        "Last ship undone.",
        "Remaining ships auto-deployed.",
        "Selected length: {v}.",
        "Cannot place ship at {c}.",
        "No ship at {c}.",
        "No ships of length {v} left.",
        "Battle started! First turn: {a}.",
        "Invalid coords ({c}).",
        "Already targeted ({c}).",
        "{a} -> {c}: MISS!",
        "{a} -> {c}: HIT! Bonus shot!",
        "{a} -> {c}: SUNK! Ships left: {v}",
        "=== SERIES TO {v} WINS ===",
        "\n>>> MATCH #{id} | Score: [{v1} : {v2}] <<<",
        "\n=== CHAMPION: {a} ({v1}:{v2}) ===",
        "\n=== RULES ===\n  Board: {v1}x{v2} | Gap: {gap} | Dir: {ori} | Halo: {halo} | Undo: {rm}\n=============\n"
    }};
}

PoliteEnDict::PoliteEnDict() {
    msgs_[static_cast<size_t>(GameEventType::DeployPhaseStart)]    = "--- Please deploy your fleet ({a}) ---";
    msgs_[static_cast<size_t>(GameEventType::ShipPlaced)]          = "Great, ship placed at {c}.";
    msgs_[static_cast<size_t>(GameEventType::InvalidDeployCoords)] = "Sorry, cannot place ship at {c}.";
    msgs_[static_cast<size_t>(GameEventType::ShotMiss)]            = "{a} fires at {c}: missed, unfortunately.";
    msgs_[static_cast<size_t>(GameEventType::ShotHit)]             = "{a} fires at {c}: splendid hit! Bonus shot.";
    msgs_[static_cast<size_t>(GameEventType::ShotKilled)]          = "{a} fires at {c}: ship sunk! Left: {v}.";
}
