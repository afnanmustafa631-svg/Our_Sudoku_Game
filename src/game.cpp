
#include "Game.h"

#include "HumanPlayer.h"
#include "ComputerPlayer.h"

#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <memory>
#include <utility>

Game::Game()
{
    currentPlayer = 1;
    againstComputer = false;
    roundFinished = false;
}

void Game::setupPlayers()
{
    int gameMode;
    int difficulty;
    int startingPlayer;
    char symbol;

    std::cout << "\n===== TIC TAC TOE =====\n";

    std::cout << "1. Player vs Player\n";
    std::cout << "2. Player vs Computer\n";
    std::cout << "Choose game mode: ";

    std::cin >> gameMode;

    if (gameMode != 1 && gameMode != 2)
    {
        throw std::invalid_argument("Invalid game mode");
    }

    againstComputer = (gameMode == 2);

    std::cout << "\nChoose your symbol (X/O): ";
    std::cin >> symbol;

    if (symbol != 'X' && symbol != 'O')
    {
        throw std::invalid_argument("Invalid symbol");
    }

    if (againstComputer)
    {
        std::cout << "\nChoose difficulty:\n";
        std::cout << "1. Easy\n";
        std::cout << "2. Medium\n";
        std::cout << "3. Hard\n";
        std::cout << "Your choice: ";

        std::cin >> difficulty;

        std::unique_ptr<Strategy> strategy;

        if (difficulty == 1)
        {
            strategy = std::make_unique<RandomStrategy>();
        }
        else if (difficulty == 2)
        {
            strategy = std::make_unique<MediumStrategy>();
        }
        else if (difficulty == 3)
        {
            strategy = std::make_unique<MinimaxStrategy>();
        }
        else
        {
            throw std::invalid_argument("Invalid difficulty");
        }

        char computerSymbol = (symbol == 'X') ? 'O' : 'X';

        player1 = std::make_unique<HumanPlayer>(
            "Player 1",
            symbol
        );

        player2 = std::make_unique<ComputerPlayer>(
            "Computer",
            computerSymbol,
            std::move(strategy)
        );
    }
    else
    {
        player1 = std::make_unique<HumanPlayer>(
            "Player 1",
            symbol
        );

        char secondSymbol = (symbol == 'X') ? 'O' : 'X';

        player2 = std::make_unique<HumanPlayer>(
            "Player 2",
            secondSymbol
        );
    }

    std::cout << "\nWho starts first?\n";
    std::cout << "1. Player 1\n";
    std::cout << "2. Player 2 / Computer\n";

    while (true)
    {
        std::cout << "Your choice: ";

        if (std::cin >> startingPlayer &&
            (startingPlayer == 1 || startingPlayer == 2))
        {
            break;
        }

        std::cout << "Invalid choice! Enter 1 or 2.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }

    currentPlayer = startingPlayer;

    std::cout << "\nGame is ready!\n";
}

void Game::displayBoard() const
{
    board.display();
}

void Game::switchPlayer()
{
    currentPlayer = (currentPlayer == 1) ? 2 : 1;
}

void Game::checkRoundResult()
{
    char winner = board.checkWinner();

    if (winner == 'X' || winner == 'O')
    {
        roundFinished = true;

        if (player1->getSymbol() == winner)
        {
            std::cout << "\n" << player1->getName() << " wins!\n";
            scoreboard.addWin(1);
        }
        else
        {
            std::cout << "\n" << player2->getName() << " wins!\n";
            scoreboard.addWin(2);
        }

        scoreboard.displayScores();
    }
    else if (board.isDraw())
    {
        roundFinished = true;

        std::cout << "\nIt's a draw!\n";

        scoreboard.addDraw();
        scoreboard.displayScores();
    }
}

void Game::playRound()
{
    if (!player1 || !player2)
    {
        std::cout << "Please setup the players first.\n";
        return;
    }

    roundFinished = false;

    while (!roundFinished)
    {
        displayBoard();

        Player* activePlayer =
            (currentPlayer == 1)
            ? player1.get()
            : player2.get();

        std::cout << "\n" << activePlayer->getName()
                  << "'s turn (" << activePlayer->getSymbol()
                  << ")\n";

        int move = activePlayer->getMove(board);

        if (!board.makeMove(move, activePlayer->getSymbol()))
        {
            std::cout << "Invalid move! Try again.\n";
            continue;
        }

        checkRoundResult();

        if (!roundFinished)
        {
            switchPlayer();
        }
    }

    displayBoard();
}

void Game::startNewRound()
{
    board.reset();
    roundFinished = false;

    int startingPlayer;

    std::cout << "\n===== NEW ROUND =====\n";
    std::cout << "Who starts first?\n";
    std::cout << "1. Player 1\n";
    std::cout << "2. Player 2 / Computer\n";

    while (true)
    {
        std::cout << "Your choice: ";

        if (std::cin >> startingPlayer &&
            (startingPlayer == 1 || startingPlayer == 2))
        {
            break;
        }

        std::cout << "Invalid choice! Enter 1 or 2.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }

    currentPlayer = startingPlayer;

    std::cout << "\nNew round started!\n";
}

void Game::resetScore()
{
    scoreboard.resetScores();

    std::cout << "\nScores have been reset!\n";
}

void Game::displayScore() const
{
    scoreboard.displayScores();
}
