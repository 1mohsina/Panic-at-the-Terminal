

#pragma once

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <random>

#include <vector>
#include "../minigame.h"

using namespace std;

class Wordle : public minigame
{

private:
    bool wordFliesLoaded;
    vector<string> answerWords;
    vector<string> allowedGuesses;
    vector <string> usedAnswers;
    string secretWord;
    vector<string> guessesThisRound;
    string keyboardStates;

    static string cleanGuess(string input)
    {
        trim(input);
        for (int i = 0; i < input.length(); i++)
        {
            input[i] = tolower(input[i]);
        }
        return input;
    }

    static bool loadWords(string &fileName, vector<string> &words)
    {
        ifstream file(fileName);
        if (!file) return false;

        string line;

        while (getline(file, line))
        {
            string word = cleanGuess(line);
            bool okayWord = word.length() == 5;

            for (int i = 0; i < word.length(); i++)
            {
                if (!isalpha(word[i])) okayWord = false;
            }

            if (okayWord) words.push_back(word);
        }
        return true;
    }

    bool isAllowed(string &word)
    {
        for (string &allowed : allowedGuesses)
        {
            if (allowed == word) return true;
        }
        return false;
    }

    void newRound()
    {
        vector <string> fresh;

        for (string &word : answerWords)
        {
            bool alreadyUsed = false;
            for (string &used : usedAnswers)
            {
                if (used == word) alreadyUsed = true;
            }
            if (!alreadyUsed) fresh.push_back(word);
        }

        if (fresh.empty())
        {
            usedAnswers.clear();
            fresh = answerWords;
        }

        secretWord = fresh[rand() % fresh.size()];
        usedAnswers.pushback(secretWord);
        guessesThisRound.clear();
        keyboardStates = string(26, ' ');
    }



};