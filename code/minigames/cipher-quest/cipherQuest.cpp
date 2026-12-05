//
// Created by mohsi on 12/01/2026.
//


#include "cipherQuest.h"
#include <ctime>
#include <fstream>
#include <iostream>
#include  <string>
#include <vector>
using namespace std;


bool cipherQuest::play()
 {
    if (solved) return true;

    startTimer();
    clearScreen();

    cout << "==================================================\n";
    cout << "               " << getTitle() << "\n";
    cout << "==================================================\n";
    cout << "Every letter was moved forward along the alphabet\n";
    cout << "by a secret number of steps (4 to 6) \nDecode the word.\n\n";
    cout << "  Encrypted word : " << spaced(cipherText) << "\n";
    cout << "  Hint           : " << hint << "\n\n";
    cout << "Attempts so far: " << attempts << "\n";
    cout << "Type /exit to return to the maze.\n";
    cout << "--------------------------------------------------\n";

    while (true) {
        cout << "\nYour answer: " << flush;

        string line;
        if (!getline(cin, line)) {
            stopTimer();
            return false;
        }

        if (trim(line).empty()) continue;

        if (isExitCommand(line)) {
            stopTimer();
            cout << "\nReturning to the maze. Your attempts and time are saved.\n";
            waitForInput("Press Enter to continue...");
            return false;
        }

        attempts++;

        if (checkAnswer(line)) {
            solved = true;
            stopTimer();
            cout << "\nCorrect! The word was " << plainText << ".\n";
            cout << "Room time: "  << timeElapsed<< " s, attempts: " << attempts << "\n";
            waitForInput("Press Enter to return to the maze...");
            return true;
        }

        cout << "Not quite. Try again or go explore other minigames.\n";
    }
}



