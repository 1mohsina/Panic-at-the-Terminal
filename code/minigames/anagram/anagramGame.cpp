#include "anagramGame.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <fstream>
#include <random>
#include <stdexcept>

using namespace std;

anagramGame::anagramGame(string wordFilePath) : minigame()
{
    roundAttempts = 0;
    loadWords(wordFilePath);
    pickNewWord();
}

void anagramGame::loadWords(const string &wordFilePath)
{
    // The program can be started from the repo root or from a build folder
    // (e.g. cmake-build-debug), so try a few relative locations.
    const string prefixes[] = {"", "../", "../../"};

    ifstream file;
    for (const string &prefix : prefixes)
    {
        file.open(prefix + wordFilePath);
        if (file.is_open()) break;
        file.clear();
    }

    if (!file.is_open())
        throw runtime_error("Unable to open anagram words file.");

    string line;
    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        string word = normalizeInput(line);
        if (word.length() < 3) continue;

        bool lettersOnly = true;
        for (char c : word)
        {
            if (c < 'A' || c > 'Z') { lettersOnly = false; break; }
        }

        if (lettersOnly) wordList.push_back(word);
    }

    if (wordList.empty())
        throw runtime_error("Anagram words file has no usable words.");
}

void anagramGame::pickNewWord()
{
    random_device rd;
    seed_seq seed{rd(), static_cast<unsigned>(chrono::steady_clock::now().time_since_epoch().count())};
    mt19937 gen(seed);

    answer = wordList[gen() % wordList.size()];
    scrambled = answer;

    // reshuffle until the scrambled word differs from the answer
    // (the counter guards against words like "LL" that cannot be changed)
    for (int tries = 0; tries < 50; tries++)
    {
        shuffle(scrambled.begin(), scrambled.end(), gen);
        if (scrambled != answer) break;
    }

    roundAttempts = 0;
}

bool anagramGame::checkAnswer(string input)
{
    return normalizeInput(input) == answer;
}

bool anagramGame::play()
{
    if (solved) return true;

    startTimer();
    clearScreen();

    cout << "==================================================\n";
    cout << "                    " << getTitle() << "\n";
    cout << "==================================================\n";
    cout << "The letters of a word have been scrambled.\n";
    cout << "Rearrange them to find the original word.\n\n";
    cout << "  Scrambled word : " << scrambled << "\n\n";
    cout << "Attempts left for this word: " << (MAX_ROUND_ATTEMPTS - roundAttempts) << "\n";
    cout << "Total attempts so far: " << attempts << "\n";
    cout << "Type /exit to return to the maze.\n";
    cout << "--------------------------------------------------\n";

    while (true)
    {
        cout << "\nYour guess: " << flush;

        string line;
        if (!getline(cin, line))
        {
            stopTimer();
            return false;
        }

        if (trim(line).empty()) continue;

        if (isExitCommand(line))
        {
            stopTimer();
            cout << "\nReturning to the maze. Your attempts and time are saved.\n";
            waitForInput("Press Enter to continue...");
            return false;
        }

        attempts++;
        roundAttempts++;

        if (checkAnswer(line))
        {
            solved = true;
            stopTimer();
            cout << "\nCorrect! The word was " << answer << ".\n";
            cout << "Room time: " << timeElapsed << " s, attempts: " << attempts << "\n";
            waitForInput("Press Enter to return to the maze...");
            return true;
        }

        if (roundAttempts >= MAX_ROUND_ATTEMPTS)
        {
            stopTimer();
            cout << "\nGame over for this word! The correct word was " << answer << ".\n";
            cout << "A new word is waiting for you next time.\n";
            pickNewWord();
            waitForInput("Press Enter to return to the maze...");
            return false;
        }

        cout << "Oops! Try again. Attempts left: " << (MAX_ROUND_ATTEMPTS - roundAttempts) << "\n";
    }
}
