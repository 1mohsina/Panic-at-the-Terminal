//
// Anagram minigame: unscramble the shown word.
//

#ifndef PANIC_AT_THE_TERMINAL_ANAGRAM_GAME_H
#define PANIC_AT_THE_TERMINAL_ANAGRAM_GAME_H

#pragma once

#include "../minigame.h"
#include <string>
#include <vector>

class anagramGame : public minigame
{
private:
    // attempts allowed per word. After this many wrong guesses the word is
    // revealed and a fresh one is picked (the total in `attempts` keeps counting).
    static const int MAX_ROUND_ATTEMPTS = 2;

    vector<string> wordList;
    string answer;
    string scrambled;
    int roundAttempts;

    void loadWords(const string &wordFilePath);
    void pickNewWord();

public:
    anagramGame(string wordFilePath = "code/minigames/anagram/anagram_words.txt");

    string getTitle() const override { return "Anagram"; }
    bool checkAnswer(string input) override;
    bool play() override;
};

#endif //PANIC_AT_THE_TERMINAL_ANAGRAM_GAME_H
