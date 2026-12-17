#include "view/ConsoleInput.hpp"
#include <iostream>
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <random>

std::optional<Point> ConsoleInput::parse_coord(const std::string& tok) {
    if (tok.size() < 2) return std::nullopt;
    char col = static_cast<char>(std::toupper(static_cast<unsigned char>(tok[0])));
    if (col < 'A' || col > 'Z') return std::nullopt;

    try {
        int row = std::stoi(tok.substr(1));
        if (row <= 0) return std::nullopt;
        return Point{col - 'A', row - 1};
    }
    catch (...) {
        return std::nullopt;
    }
}

std::optional<Orientation> ConsoleInput::parse_orient(const std::string& tok) {
    std::string t = tok;
    for (char& c : t) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (t == "0" || t == "h" || t == "hor") return Orientation::Horizontal;
    if (t == "1" || t == "v" || t == "ver") return Orientation::Vertical;
    if (t == "2" || t == "dr" || t == "diag1") return Orientation::DiagonalDownRight;
    if (t == "3" || t == "ur" || t == "diag2") return Orientation::DiagonalUpRight;
    return std::nullopt;
}


Point ConsoleInput::read_shot(const BoardSnapshot&, Lang lang) {
    bool en = (lang == Lang::En);
    while (true) {
        std::cout << (en ? "Enter shot (e.g. A5 or 0 4): " : "Введите выстрел (например A5 или 0 4): ");
        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) throw std::runtime_error("Input stream closed");
            std::cin.clear();
            continue;
        }
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string first;
        iss >> first;
        if (auto pt = parse_coord(first)) return *pt;

        try {
            int x = std::stoi(first), y = 0;
            if (iss >> y) return Point{x, y};
        }
        catch (...) {}
        std::cout << (en ? "Invalid format. Use A5 or x y.\n" : "Неверный формат. Используйте A5 или x y.\n");
    }
}


DeployCommand ConsoleInput::read_deploy(int sel_len, bool diag, bool can_undo, bool allow_rm, Lang lang) {
    bool en = (lang == Lang::En);
    while (true) {
        if (en) {
            std::cout << "Ship: [" << sel_len << "-deck]. Cmds: <coord> <dir>, len <N>, "
                      << (allow_rm ? "del <coord>, " : "") << (can_undo ? "undo, " : "") << "auto\n"
                      << "Dirs: h (0), v (1)" << (diag ? ", dr (2), ur (3)" : "") << "\n> ";
        }
        else {
            std::cout << "Корабль: [" << sel_len << "-пал]. Команды: <коорд> <напр>, len <N>, "
                      << (allow_rm ? "del <коорд>, " : "") << (can_undo ? "undo, " : "") << "auto\n"
                      << "Напр.: h (0), v (1)" << (diag ? ", dr (2), ur (3)" : "") << "\n> ";
        }

        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) throw std::runtime_error("Input stream closed");
            std::cin.clear();
            continue;
        }
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        std::string low = cmd;
        for (char& c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        if (low == "auto") return DeployCommand{DeployCommandType::AutoFinish};
        if (low == "undo") {
            if (can_undo) return DeployCommand{DeployCommandType::Undo};
            std::cout << (en ? "Nothing to undo.\n" : "Нечего отменять.\n");
            continue;
        }
        if (low == "len" || low == "size") {
            int req = 0;
            if (iss >> req && req > 0) return DeployCommand{DeployCommandType::SelectLength, {0, 0}, Orientation::Horizontal, req};
            std::cout << (en ? "Specify length.\n" : "Укажите длину.\n");
            continue;
        }
        if (low == "del" || low == "rm" || low == "remove") {
            if (!allow_rm) continue;
            std::string tok;
            if (!(iss >> tok)) continue;
            if (auto pt = parse_coord(tok)) return DeployCommand{DeployCommandType::RemoveAt, *pt};
            try {
                int x = std::stoi(tok), y = 0;
                if (iss >> y) return DeployCommand{DeployCommandType::RemoveAt, Point{x, y}};
            }
            catch (...) {}
            continue;
        }

        Point start{0, 0};
        std::string dir_tok;
        if (auto pt = parse_coord(cmd)) {
            start = *pt;
            if (!(iss >> dir_tok)) dir_tok = "h";
        }
        else {
            try {
                start.x = std::stoi(cmd);
                if (!(iss >> start.y)) continue;
                if (!(iss >> dir_tok)) dir_tok = "h";
            }
            catch (...) {
                std::cout << (en ? "Unknown command.\n" : "Неизвестная команда.\n");
                continue;
            }
        }

        auto or_opt = parse_orient(dir_tok);
        if (!or_opt) {
            std::cout << (en ? "Bad direction.\n" : "Неверное направление.\n");
            continue;
        }
        if (!diag && (*or_opt == Orientation::DiagonalDownRight || *or_opt == Orientation::DiagonalUpRight)) {
            std::cout << (en ? "Diagonals disabled.\n" : "Диагонали отключены.\n");
            continue;
        }
        return DeployCommand{DeployCommandType::Place, start, *or_opt};
    }
}


bool StarterPrompt::ask_starter(Lang lang) {
    bool en = (lang == Lang::En);
    while (true) {
        std::cout << (en ? "First turn? (1 - P1, 2 - P2, r - random): "
                         : "Кто ходит первым? (1 - Игрок 1, 2 - Игрок 2, r - случайно): ");
        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) throw std::runtime_error("Input stream closed");
            std::cin.clear();
            continue;
        }
        if (line == "1") return true;
        if (line == "2") return false;
        if (line == "r" || line == "R") return (std::random_device{}() % 2) == 0;
    }
}
