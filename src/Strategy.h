#ifndef STRATEGY_H
#define STRATEGY_H

#include "Board.h"

class Strategy
{
public:
    virtual int chooseMove(const Board& board, char computerSymbol) = 0;

    virtual ~Strategy() = default;
};

#endif