#ifndef PLAYER_H
#define PLAYER_H

#include <string>
using namespace std ;


class Board;

class Player
{
protected:
    string name;
    char symbol;

public:

    // Constructor
    Player(string name, char symbol);

    // Get player name
    string getName() const;

    // Get player symbol
    char getSymbol() const;

    // Virtual function
    virtual int getMove(const Board& board) = 0;

    // Virtual destructor
    virtual ~Player();
};

#endif