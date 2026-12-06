#include <iostream>
#include "cipher-quest/cipherQuest.h"
#include "wordle/wordle.h"
using namespace std;


int main()
{
    cipherQuest game;
    int visit = 0;

    while (!game.getSolved() && cin) {
        visit++;
        game.play();
    }

    cout << "\n----result ----\n";
    cout << "Solved: " << (game.getSolved() ? "Yes" : "No") << "\n";
    cout << "Visits: " << visit << "\n";
    cout << "Attempts so far: " << game.getAttempts() << "\n";
    cout << "Time: " << game.getTimeElapsed() << " s\n";


    return 0;


}