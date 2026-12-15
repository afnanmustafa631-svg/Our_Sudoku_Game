cmake_minimum_required(VERSION 3.16)

project(TicTacToeGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(GAME_SOURCES
    ../src/board.cpp
    ../src/player.cpp
    ../src/humanplayer.cpp
    ../src/computerplayer.cpp
    ../src/strategy.cpp
    ../src/randomstrategy.cpp
    ../src/mediumstrategy.cpp
    ../src/minimaxstrategy.cpp
    ../src/scoreboard.cpp
)

add_executable(TicTacToeGUI
    main.cpp
    mainwindow.cpp
    mainwindow.h
    ${GAME_SOURCES}
)

target_include_directories(TicTacToeGUI PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)

target_link_libraries(TicTacToeGUI PRIVATE Qt6::Widgets)
