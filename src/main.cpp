#include "Game.h"

#include <iostream>

int main()
{
    Game game;

    try
    {
        game.setupPlayers();

        int choice;

        do
        {
            game.playRound();

            std::cout << "\n===== MENU =====\n";
            std::cout << "1. New Round\n";
            std::cout << "2. Reset Score\n";
            std::cout << "3. Exit\n";
            std::cout << "Choose: ";

            std::cin >> choice;

            if (choice == 1)
            {
                game.startNewRound();
            }
            else if (choice == 2)
            {
                game.resetScore();
                game.startNewRound();
            }
            else if (choice != 3)
            {
                std::cout << "Invalid choice!\n";
            }

        } while (choice != 3);
    }
    catch (const std::exception& error)
    {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }

    std::cout << "\nThanks for playing!\n";

    return 0;
}