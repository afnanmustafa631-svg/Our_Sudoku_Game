#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"
#include "Board.h"

class HumanPlayer : public Player
{
public:

    // Constructor
    HumanPlayer(std::string name, char symbol);

    // Get move from human player
    int getMove(const Board& board) override;
};

#endif