cmake_minimum_required(VERSION 3.20)
project(PanicAtTheTerminal)

set(CMAKE_CXX_STANDARD 17)

add_executable(CipherQuestTest
        code/minigames/game_test.cpp
        code/minigames/cipher-quest/cipherQuest.cpp
        code/minigames/wordle/wordle.cpp
        code/minigames/anagram/anagramGame.cpp
)
