#pragma once
#include "core/GameCfg.hpp"

class ArgParser {
public:
    static bool check_pwd();
    static void print_help(bool adv = false, Lang lang = Lang::Both);
    static GameCfg parse(int argc, char* argv[]);
};
