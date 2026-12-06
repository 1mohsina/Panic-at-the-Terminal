#include <iostream>
#include "cipher-quest/cipherQuest.h"
#include "wordle/wordle.h"
using namespace std;

void runGame(minigame &game)
{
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

}

int main()
{


    cout << "Choose a minigame:\n\n";
    cout << "1. Cipher Quest\n";
    cout << "2. Wordle\n";
    cout << "> " << flush;

    string choice;
    getline(cin, choice);

    if (choice == "1")
    {
        cipherQuest game;
        runGame(game);
    }
    else if (choice == "2")
    {
        wordle game;
        runGame(game);
    }
    else
    {
        cout << "Please enter 1 or 2.\n";
    }

    return 0;


}