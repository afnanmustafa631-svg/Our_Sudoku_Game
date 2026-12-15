#include "Player.h"
#include <stdexcept>

Player::Player(std::string name, char symbol)
{
    if (symbol != 'X' && symbol != 'O')
    {
        throw std::invalid_argument("Symbol must be X or O");
    }

    this->name = name;
    this->symbol = symbol;
}

// Get player name
std::string Player::getName() const
{
    return name;
}

// Get player symbol
char Player::getSymbol() const
{
    return symbol;
}

// Destructor
Player::~Player()
{
}