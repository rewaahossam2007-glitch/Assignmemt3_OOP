#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
#include <memory>

void play_numerical_tic_tac_toe() {
    auto ui = std::make_shared<Numerical_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Numerical_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Numerical Tic-Tac-Toe (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_numerical_tic_tac_toe();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}