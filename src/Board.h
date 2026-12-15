#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <vector>
using namespace std;

class Board
{
private:
    char cells[3][3];

public:
    // Constructor
    Board();

    // Display the board
    void display() const;

    // Check if a position is empty
    bool isValidMove(int position) const;

    // Place X or O on the board
    bool makeMove(int position, char symbol);

    // Check for a winner
    char checkWinner() const;

    // Check for a draw
    bool isDraw() const;

    // Reset the board
    void reset();

    // Get the value of a specific position
    char getCell(int position) const;

    // Get all empty positions
    vector<int> getAvailableMoves() const;
};

#endif