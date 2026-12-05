//
// Created by mohsi on 11/24/2026.
//

#ifndef PANIC_AT_THE_TERMINAL_MINIGAME_H
#define PANIC_AT_THE_TERMINAL_MINIGAME_H


#pragma once

#include <cctype>
#include <chrono>
#include <iostream>
#include <string>
using namespace std;

class minigame
{

private:
    using Clock = chrono::steady_clock;
    Clock::time_point visitStart;
    bool timeRunning;


protected:
    int attempts;
    double timeElapsed;
    bool solved;

    void startTimer()
    {
        visitStart = Clock::now();
        timeRunning = true;
    }

    void stopTimer()
    {
        if (!timeRunning) return;
        timeElapsed += chrono::duration<double>(Clock::now() - visitStart).count();
        timeRunning = false;
    }

    static void clearScreen()
    {
        cout << "\033[2J\033[1;1H" << flush;
    }


    static void waitForInput(const string &input = "Press Enter to continue")
    {
        cout << input << flush;
        string ignoreThisInput;
        getline(cin, ignoreThisInput);

    }

    static string trim(string &input)
    {
        while (!input.empty() && isspace(input.front()))
        {
            input.erase(0,1);
        }

        while (!input.empty() && isspace(input.back()))
        {
            input.pop_back();
        }

        return input;
    }


    static string normalizeInput(string &input)
    {
        string cleaned = trim(input);
        for (int i = 0; i < cleaned.length(); i++)
        {
            cleaned[i] = toupper(cleaned[i]);
        }

        return cleaned;
    }

    [[nodiscard]] static bool isExitCommand(string input)
    {
        return normalizeInput(input) == "/EXIT";
    }

public:
    minigame()
    {
        timeRunning = false;
        attempts = 0;
        timeElapsed = 0.0;
        solved = false;

    }


    virtual ~minigame() = default;

    virtual bool play() = 0;
    virtual bool checkAnswer(string input) = 0;
    virtual string getTitle() const = 0;



    int getAttempts() const { return attempts; }
    double getTimeElapsed() const { return timeElapsed; }
    bool getSolved() const { return solved; }

};


#endif //PANIC_AT_THE_TERMINAL_MINIGAME_H
