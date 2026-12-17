#pragma once
#include <string>
#include <optional>
#include "core/Types.hpp"
#include "core/GameCfg.hpp"
#include "view/GameSnapshot.hpp"

class ConsoleInput {
private:
    static std::optional<Point> parse_coord(const std::string& tok);
    static std::optional<Orientation> parse_orient(const std::string& tok);

public:
    static Point read_shot(const BoardSnapshot& target, Lang lang = Lang::Ru);
    static DeployCommand read_deploy(int sel_len, bool diag, bool can_undo, bool allow_rm, Lang lang = Lang::Ru);
};


class StarterPrompt {
public:
    static bool ask_starter(Lang lang = Lang::Ru);
};
