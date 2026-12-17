#include <iostream>
#include <exception>
#include "core/GameLauncher.hpp"
#include "core/ArgParser.hpp"

int main(int argc, char* argv[]) {
    try {
        GameLauncher app;
        app.launch(argc, argv);
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка / Error: " << e.what() << "\n";
        ArgParser::print_help(false);
        return 1;
    }
    return 0;
}
