// tests.cpp - test suite for the Tic-Tac-Toe OOP project
#include <iostream>
#include <vector>
#include <string>
#include "Board.h"
#include "Player.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "Strategy.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "Scoreboard.h"

using namespace std;

static int passed = 0;
static int failed = 0;

static void check(bool condition, const string& name)
{
    if (condition) { passed++; cout << "[PASS] " << name << endl; }
    else { failed++; cout << "[FAIL] " << name << endl; }
}

static void fill(Board& b, const string& pattern)
{
    for (int i = 1; i <= 9; i++)
    {
        char c = pattern[i - 1];
        if (c == 'X' || c == 'O') b.makeMove(i, c);
    }
}

static void testBoard()
{
    cout << "\n--- Board ---" << endl;
    Board b;
    check(b.checkWinner() == ' ', "empty board has no winner");
    check(!b.isDraw(), "empty board is not a draw");
    check(b.getAvailableMoves().size() == 9, "empty board has 9 available moves");

    check(!b.isValidMove(0), "position 0 is invalid");
    check(!b.isValidMove(10), "position 10 is invalid");
    check(b.isValidMove(1), "position 1 is valid on empty board");

    check(b.makeMove(1, 'X'), "valid move accepted");
    check(!b.makeMove(1, 'O'), "occupied cell rejected");
    check(!b.makeMove(2, 'Z'), "invalid symbol rejected");
    check(b.getCell(1) == 'X', "getCell returns the placed symbol");
    check(b.getCell(0) == '\0', "getCell out of range returns null char");
    check(b.getAvailableMoves().size() == 8, "8 available moves after one move");

    Board r; r.makeMove(1, 'X'); r.reset();
    check(r.getCell(1) == ' ' && r.getAvailableMoves().size() == 9, "reset clears the board");

    Board row1; fill(row1, "XXXOO    ");
    check(row1.checkWinner() == 'X', "row 1 win detected");
    Board row2; fill(row2, "OO XXX   ");
    check(row2.checkWinner() == 'X', "row 2 win detected");
    Board row3; fill(row3, "OO OO XXX");
    check(row3.checkWinner() == 'X', "row 3 win detected");
    Board col1; fill(col1, "XOOXOOXOO");
    check(col1.checkWinner() == 'X', "column 1 win detected");
    Board col2; fill(col2, "OX OX O X");
    check(col2.checkWinner() == 'O', "column 2 win detected");
    Board col3; fill(col3, "XXOXXO  O");
    check(col3.checkWinner() == 'O', "column 3 win detected");
    Board diag1; fill(diag1, "XOO XO  X");
    check(diag1.checkWinner() == 'X', "main diagonal win detected");
    Board diag2; fill(diag2, "OOX X X O");
    check(diag2.checkWinner() == 'X', "anti diagonal win detected");

    Board draw; fill(draw, "XOXXOOOXX");
    check(draw.checkWinner() == ' ', "full board with no line has no winner");
    check(draw.isDraw(), "full board with no line is a draw");
    check(draw.getAvailableMoves().empty(), "no available moves on a full board");

    Board partialDraw; fill(partialDraw, "XOXOXOXO ");
    check(!partialDraw.isDraw(), "board with an empty cell is not a draw");
}

static void testScoreboard()
{
    cout << "\n--- Scoreboard ---" << endl;
    Scoreboard s;
    check(s.getPlayer1Wins() == 0 && s.getPlayer2Wins() == 0 && s.getDraws() == 0,
          "new scoreboard starts at zero");
    s.addWin(1);
    check(s.getPlayer1Wins() == 1, "player 1 win counted");
    s.addWin(2);
    check(s.getPlayer2Wins() == 1, "player 2 win counted");
    s.addDraw();
    check(s.getDraws() == 1, "draw counted");
    s.resetScores();
    check(s.getPlayer1Wins() == 0 && s.getPlayer2Wins() == 0 && s.getDraws() == 0,
          "reset clears the scores");
}

static void testStrategies()
{
    cout << "\n--- Strategies ---" << endl;
    RandomStrategy randomStrategy;
    Board empty;
    int move = randomStrategy.chooseMove(empty, 'O');
    check(move >= 1 && move <= 9, "random strategy returns a position in range");
    check(empty.isValidMove(move), "random strategy returns an empty cell");

    Board full; fill(full, "XOXXOOOXX");
    check(randomStrategy.chooseMove(full, 'O') == -1, "random strategy returns -1 on a full board");

    MediumStrategy medium;
    Board win; fill(win, "OO       ");
    check(medium.chooseMove(win, 'O') == 3, "medium strategy completes its own line");
    Board block; fill(block, "XX       ");
    check(medium.chooseMove(block, 'O') == 3, "medium strategy blocks the opponent");
    Board free3; 
    check(medium.chooseMove(free3, 'O') == 5, "medium strategy takes the centre when free");
    check(medium.chooseMove(full, 'O') == -1, "medium strategy returns -1 on a full board");

    MinimaxStrategy minimax;
    Board mwin; fill(mwin, "OO       ");
    check(minimax.chooseMove(mwin, 'O') == 3, "minimax completes its own line");
    Board mblock; fill(mblock, "XX       ");
    check(minimax.chooseMove(mblock, 'O') == 3, "minimax blocks the opponent");
    check(minimax.chooseMove(full, 'O') == -1, "minimax returns -1 on a full board");

    // minimax must never lose against random play
    int losses = 0;
    for (int game = 0; game < 100; game++)
    {
        Board g;
        char turn = 'X';
        while (g.checkWinner() == ' ' && !g.isDraw())
        {
            int mv;
            if (turn == 'X') mv = randomStrategy.chooseMove(g, 'X');
            else mv = minimax.chooseMove(g, 'O');
            if (mv == -1) break;
            g.makeMove(mv, turn);
            turn = (turn == 'X') ? 'O' : 'X';
        }
        if (g.checkWinner() == 'X') losses++;
    }
    check(losses == 0, "minimax never loses in 100 games against random play");
}

static void testPolymorphism()
{
    cout << "\n--- Player hierarchy ---" << endl;
    HumanPlayer human("Player 1", 'X');
    check(human.getName() == "Player 1", "human player keeps its name");
    check(human.getSymbol() == 'X', "human player keeps its symbol");

    unique_ptr<Player> computer = make_unique<ComputerPlayer>(
        "Computer", 'O', make_unique<MinimaxStrategy>());
    check(computer->getName() == "Computer", "computer player name through the base class");
    check(computer->getSymbol() == 'O', "computer player symbol through the base class");

    Board b;
    int mv = computer->getMove(b);
    check(mv >= 1 && mv <= 9, "base-class pointer asks the computer for a move");

    ComputerPlayer* cp = static_cast<ComputerPlayer*>(computer.get());
    cp->setStrategy(make_unique<RandomStrategy>());
    int mv2 = cp->getMove(b);
    check(mv2 >= 1 && mv2 <= 9, "strategy can be swapped at runtime");
}

int main()
{
    cout << "===== TIC TAC TOE TEST SUITE =====" << endl;
    testBoard();
    testScoreboard();
    testStrategies();
    testPolymorphism();

    cout << "\n===== RESULT =====" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed == 0 ? 0 : 1;
}
