#include "Board.h"

// Constructor
Board::Board()
{
    reset();
}

// Reset the board
void Board::reset()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cells[i][j] = ' ';
        }
    }
}

// Display the board
void Board::display() const
{
    int position = 1;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (cells[i][j] == ' ')
                cout << " " << position << " ";
            else
                cout << " " << cells[i][j] << " ";

            if (j < 2)
                cout << "|";

            position++;
        }

        cout << endl;

        if (i < 2)
            cout << "-----------" << endl;
    }
}

// Check if a move is valid
bool Board::isValidMove(int position) const
{
    if (position < 1 || position > 9)
        return false;

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    return cells[row][col] == ' ';
}

// Make a move
bool Board::makeMove(int position, char symbol)
{
    if (!isValidMove(position))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    cells[row][col] = symbol;

    return true;
}

// Get cell value
char Board::getCell(int position) const
{
    if (position < 1 || position > 9)
        return '\0';

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    return cells[row][col];
}

// Get available positions
vector<int> Board::getAvailableMoves() const
{
    vector<int> moves;

    for (int i = 1; i <= 9; i++)
    {
        if (isValidMove(i))
        {
            moves.push_back(i);
        }
    }

    return moves;
}

// Check for a winner
char Board::checkWinner() const
{
    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (cells[i][0] != ' ' &&
            cells[i][0] == cells[i][1] &&
            cells[i][1] == cells[i][2])
        {
            return cells[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (cells[0][j] != ' ' &&
            cells[0][j] == cells[1][j] &&
            cells[1][j] == cells[2][j])
        {
            return cells[0][j];
        }
    }

    // Check main diagonal
    if (cells[0][0] != ' ' &&
        cells[0][0] == cells[1][1] &&
        cells[1][1] == cells[2][2])
    {
        return cells[0][0];
    }

    // Check secondary diagonal
    if (cells[0][2] != ' ' &&
        cells[0][2] == cells[1][1] &&
        cells[1][1] == cells[2][0])
    {
        return cells[0][2];
    }

    return ' ';
}

// Check for a draw
bool Board::isDraw() const
{
    return checkWinner() == ' ' &&
           getAvailableMoves().empty();
}