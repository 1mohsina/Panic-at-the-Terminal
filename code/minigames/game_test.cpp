#include <iostream>
#include "cipher-quest/cipherQuest.h"
#include "wordle/wordle.h"
#include "anagram/anagramGame.h"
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
    cout << "3. Anagram\n";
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
    else if (choice == "3")
    {
        anagramGame game;
        runGame(game);
    }
    else
    {
        cout << "Please enter 1, 2 or 3.\n";
    }

    return 0;


}