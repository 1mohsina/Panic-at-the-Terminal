cmake_minimum_required(VERSION 3.20)
project(PanicAtTheTerminal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
        code/src/GENERATE_MAZE
        code/src/PLAYER_MOVEMENT
)

add_executable(test_maze
        code/src/GENERATE_MAZE/maze.cpp
        code/src/GENERATE_MAZE/maze.h
        code/src/GENERATE_MAZE/text_maze.cpp
)

add_executable(player_demo
        code/src/GENERATE_MAZE/maze.cpp
        code/src/PLAYER_MOVEMENT/player.cpp
        code/src/PLAYER_MOVEMENT/test_player.cpp
)