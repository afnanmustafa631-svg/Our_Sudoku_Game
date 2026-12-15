#include "HumanPlayer.h"
#include <iostream>
#include <limits>

using namespace std;

// Constructor
HumanPlayer::HumanPlayer(string name, char symbol)
    : Player(name, symbol)
{
}

// Get move from human player
int HumanPlayer::getMove(const Board& board)
{
    int position;

    while (true)
    {
        cout << name << " (" << symbol << "), enter your move (1-9): ";

        if (!(cin >> position))
        {
            cout << "Invalid input! Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        if (!board.isValidMove(position))
        {
            cout << "Invalid move! Choose an empty position between 1 and 9.\n";
            continue;
        }

        return position;
    }
}