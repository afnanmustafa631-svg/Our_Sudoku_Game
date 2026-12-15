#ifndef SCOREBOARD_H
#define SCOREBOARD_H

class Scoreboard
{
private:
    int player1Wins;
    int player2Wins;
    int draws;

public:
    Scoreboard();

    void addWin(int playerNumber);
    void addDraw();

    int getPlayer1Wins() const;
    int getPlayer2Wins() const;
    int getDraws() const;

    void resetScores();
    void displayScores() const;
};

#endif