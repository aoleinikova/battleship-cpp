cmake_minimum_required(VERSION 3.14)
project(battleship CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(include)

set(LIB_SOURCES
    src/model/Ship.cpp
    src/model/Fleet.cpp
    src/model/Board.cpp
    src/placer/ShipPlacer.cpp
    src/placer/FleetDeployer.cpp
    src/strategy/RandStrat.cpp
    src/strategy/HuntStrat.cpp
    src/strategy/ProbStrat.cpp
    src/view/MsgFormatter.cpp
    src/view/Dicts.cpp
    src/view/HelpDict.cpp
    src/view/ConsoleView.cpp
    src/view/FileLogView.cpp
    src/view/PvpFileView.cpp
    src/view/ConsoleInput.cpp
    src/view/ConsoleMenu.cpp
    src/core/Action.cpp
    src/core/Game.cpp
    src/core/ArgParser.cpp
    src/core/GameLauncher.cpp
)

add_library(battleship_lib STATIC ${LIB_SOURCES})

add_executable(battleship main.cpp)
target_link_libraries(battleship PRIVATE battleship_lib)

enable_testing()
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(run_tests
    tests/test_model.cpp
    tests/test_placer.cpp
    tests/test_strategy.cpp
    tests/test_view.cpp
    tests/test_core.cpp
)
target_link_libraries(run_tests PRIVATE battleship_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
