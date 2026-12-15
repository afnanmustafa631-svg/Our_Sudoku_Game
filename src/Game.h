#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include "Scoreboard.h"

#include <memory>

class Game
{
private:
    Board board;
    Scoreboard scoreboard;

    std::unique_ptr<Player> player1;
    std::unique_ptr<Player> player2;

    int currentPlayer;
    bool againstComputer;
    bool roundFinished;

public:
    Game();

    void setupPlayers();
    void playRound();
    void startNewRound();
    void resetScore();

    void displayScore() const;
    void displayBoard() const;

private:
    void switchPlayer();
    void checkRoundResult();
};

#endif