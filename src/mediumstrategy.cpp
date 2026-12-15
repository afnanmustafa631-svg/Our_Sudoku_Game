#include "MediumStrategy.h"
#include <vector>
#include <cstdlib>
#include <ctime>

int MediumStrategy::chooseMove(const Board& board, char computerSymbol)
{
    std::vector<int> availableMoves = board.getAvailableMoves();

    if (availableMoves.empty())
    {
        return -1;
    }

    char opponentSymbol = (computerSymbol == 'X') ? 'O' : 'X';

    // Step 1: Try to win.
    for (int move : availableMoves)
    {
        Board tempBoard = board;
        tempBoard.makeMove(move, computerSymbol);

        if (tempBoard.checkWinner() == computerSymbol)
        {
            return move;
        }
    }

    // Step 2: Block the opponent from winning.
    for (int move : availableMoves)
    {
        Board tempBoard = board;
        tempBoard.makeMove(move, opponentSymbol);

        if (tempBoard.checkWinner() == opponentSymbol)
        {
            return move;
        }
    }

    // Step 3: Take the center if available.
    if (board.isValidMove(5))
    {
        return 5;
    }

    // Step 4: Take a corner if available.
    std::vector<int> corners = {1, 3, 7, 9};

    for (int corner : corners)
    {
        if (board.isValidMove(corner))
        {
            return corner;
        }
    }

    // Step 5: Choose a random available move.
    static bool seeded = false;

    if (!seeded)
    {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    int randomIndex = std::rand() % availableMoves.size();

    return availableMoves[randomIndex];
}