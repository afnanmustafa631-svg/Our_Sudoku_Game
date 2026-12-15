#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"
#include "Strategy.h"
#include <memory>

class ComputerPlayer : public Player
{
private:
    std::unique_ptr<Strategy> strategy;

public:
    ComputerPlayer(
        std::string name,
        char symbol,
        std::unique_ptr<Strategy> strategy
    );

    int getMove(const Board& board) override;

    void setStrategy(std::unique_ptr<Strategy> newStrategy);
};

#endif