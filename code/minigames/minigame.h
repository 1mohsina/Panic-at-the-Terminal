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

    void clearScreen()
    {
        cout << "\033[2J\033[1;1H" << flush;
    }



};


#endif //PANIC_AT_THE_TERMINAL_MINIGAME_H
