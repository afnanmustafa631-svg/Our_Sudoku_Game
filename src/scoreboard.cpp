#include "Scoreboard.h"
#include <iostream>
#include <stdexcept>

Scoreboard::Scoreboard()
{
    player1Wins = 0;
    player2Wins = 0;
    draws = 0;
}

void Scoreboard::addWin(int playerNumber)
{
    if (playerNumber == 1)
    {
        player1Wins++;
    }
    else if (playerNumber == 2)
    {
        player2Wins++;
    }
    else
    {
        throw std::invalid_argument("Player number must be 1 or 2");
    }
}

void Scoreboard::addDraw()
{
    draws++;
}

int Scoreboard::getPlayer1Wins() const
{
    return player1Wins;
}

int Scoreboard::getPlayer2Wins() const
{
    return player2Wins;
}

int Scoreboard::getDraws() const
{
    return draws;
}

void Scoreboard::resetScores()
{
    player1Wins = 0;
    player2Wins = 0;
    draws = 0;
}

void Scoreboard::displayScores() const
{
    std::cout << "\n===== SCOREBOARD =====\n";
    std::cout << "Player 1 Wins: " << player1Wins << '\n';
    std::cout << "Player 2 Wins: " << player2Wins << '\n';
    std::cout << "Draws: " << draws << '\n';
    std::cout << "======================\n";
}