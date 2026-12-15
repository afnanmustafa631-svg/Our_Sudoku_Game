#include "RandomStrategy.h"
#include <cstdlib>
#include <ctime>
#include <vector>

int RandomStrategy::chooseMove(const Board& board, char computerSymbol)
{
    std::vector<int> availableMoves = board.getAvailableMoves();

    if (availableMoves.empty())
    {
        return -1;
    }

    static bool seeded = false;

    if (!seeded)
    {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    int randomIndex = std::rand() % availableMoves.size();

    return availableMoves[randomIndex];
}