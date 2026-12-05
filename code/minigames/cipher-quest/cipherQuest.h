//
// Created by mohsi on 12/01/2026.
//

#ifndef PANIC_AT_THE_TERMINAL_CIPHER_QUEST_H
#define PANIC_AT_THE_TERMINAL_CIPHER_QUEST_H


#pragma once


#include "../minigame.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

class cipherQuest : public minigame
{
private:
    string plainText;
    string cipherText;
    string hint;


    static bool lettersOnly (string text)
    {
        if (text.empty()) return false;

        for (int i = 0; i < text.length(); i++)
        {
            if (text[i] < 'A' || text[i] > 'Z') return false;
        }

        return true;
    }

    static string spaced(string text)
    {
        string spacedText;

        for (int i = 0; i < text.length(); i++)
        {
            if (i > 0) spacedText += ' ';
            spacedText += text[i];
        }

        return spacedText;
    }

    void loadWord(string wordFilePath)
    {
        ifstream file(wordFilePath);

        if (!file.is_open())
            throw runtime_error("Unable to open cipher words file.");


        vector<string> words;
        vector<string> hints;
        string line;

        while (getline(file, line))
        {
            int barIndex = line.find('|');
            if (barIndex == -1) continue;

            string rawWord = line.substr(0, barIndex);
            string rawHint = line.substr(barIndex + 1);

            string word = normalizeInput(rawWord);
            string wordHint = trim(rawHint);

            if (lettersOnly(word) && !wordHint.empty())
            {
                words.push_back(word);
                hints.push_back(wordHint);
            }
        }


        srand(time(0));
        int randomIndex = rand() % words.size();
        plainText = words[randomIndex];
        hint = hints[randomIndex];

        int shift = 4 + (rand() % 3);
        cipherText = plainText;


        for (int i = 0; i < cipherText.length(); i++)
        {
            cipherText[i] = 'A' + (cipherText[i] - 'A' - shift + 26) % 26;
        }
    }

public:
    cipherQuest(string wordFilePath = "code/minigames/cipher-quest/cipher_words.txt") : minigame()
    {
        loadWord(std::move(wordFilePath));
    }

    string getTitle() const override { return "Cipher Quest"; }
    bool checkAnswer(string input) override {
        return normalizeInput(input) == plainText;
    }
    bool play();


};
#endif //PANIC_AT_THE_TERMINAL_CIPHER_QUEST_H
