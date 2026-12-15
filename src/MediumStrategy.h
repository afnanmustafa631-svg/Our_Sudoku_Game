#ifndef MEDIUMSTRATEGY_H
#define MEDIUMSTRATEGY_H

#include "Strategy.h"

class MediumStrategy : public Strategy
{
public:
    int chooseMove(const Board& board, char computerSymbol) override;
};

#endif