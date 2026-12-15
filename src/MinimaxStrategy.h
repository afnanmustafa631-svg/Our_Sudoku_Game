#ifndef MINIMAXSTRATEGY_H
#define MINIMAXSTRATEGY_H

#include "Strategy.h"

class MinimaxStrategy : public Strategy
{
public:
    int chooseMove(const Board& board, char computerSymbol) override;

private:
    int minimax(Board board, bool isMaximizing,
                char computerSymbol, char opponentSymbol,
                int depth);

};

#endif