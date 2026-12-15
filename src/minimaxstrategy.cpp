#include "MinimaxStrategy.h"
#include <algorithm>
#include <vector>

int MinimaxStrategy::chooseMove(const Board& board, char computerSymbol)
{
    std::vector<int> availableMoves = board.getAvailableMoves();

    if (availableMoves.empty())
    {
        return -1;
    }

    char opponentSymbol = (computerSymbol == 'X') ? 'O' : 'X';

    int bestScore = -1000;
    int bestMove = availableMoves[0];

    for (int move : availableMoves)
    {
        Board tempBoard = board;
        tempBoard.makeMove(move, computerSymbol);

        int score = minimax(
            tempBoard,
            false,
            computerSymbol,
            opponentSymbol,
            1
        );

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int MinimaxStrategy::minimax(
    Board board,
    bool isMaximizing,
    char computerSymbol,
    char opponentSymbol,
    int depth)
{
    char winner = board.checkWinner();

    if (winner == computerSymbol)
    {
        return 10 - depth;
    }

    if (winner == opponentSymbol)
    {
        return depth - 10;
    }

    if (board.isDraw())
    {
        return 0;
    }

    std::vector<int> availableMoves = board.getAvailableMoves();

    if (isMaximizing)
    {
        int bestScore = -1000;

        for (int move : availableMoves)
        {
            Board tempBoard = board;
            tempBoard.makeMove(move, computerSymbol);

            int score = minimax(
                tempBoard,
                false,
                computerSymbol,
                opponentSymbol,
                depth + 1
            );

            bestScore = std::max(bestScore, score);
        }

        return bestScore;
    }
    else
    {
        int bestScore = 1000;

        for (int move : availableMoves)
        {
            Board tempBoard = board;
            tempBoard.makeMove(move, opponentSymbol);

            int score = minimax(
                tempBoard,
                true,
                computerSymbol,
                opponentSymbol,
                depth + 1
            );

            bestScore = std::min(bestScore, score);
        }

        return bestScore;
    }
}