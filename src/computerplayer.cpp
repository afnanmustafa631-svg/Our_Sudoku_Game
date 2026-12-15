#include "ComputerPlayer.h"
#include <stdexcept>

ComputerPlayer::ComputerPlayer(
    std::string name,
    char symbol,
    std::unique_ptr<Strategy> strategy
)
    : Player(name, symbol), strategy(std::move(strategy))
{
    if (this->strategy == nullptr)
    {
        throw std::invalid_argument("Strategy cannot be null");
    }
}

int ComputerPlayer::getMove(const Board& board)
{
    return strategy->chooseMove(board, symbol);
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> newStrategy)
{
    if (newStrategy == nullptr)
    {
        throw std::invalid_argument("Strategy cannot be null");
    }

    strategy = std::move(newStrategy);
}