#include "menu.h"
#include "SUS.h"
#include "Four_in_a_row.h"
#include "Tic_Tac_Toe_5x5.h"
#include "Word_tic_tac_toe.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "Tic_Tac_4x4.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "Numerical_Tic_Tac_Toe.h"
#include "infinity_tic_tac_toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void Menu::display() const {
    cout << "\n=================================\n";
    cout << "         Choose a Game:\n";
    cout << "=================================\n";
    cout << "1. SUS\n";
    cout << "2. Four-in-a-Row\n";
    cout << "3. 5x5 Tic-Tac-Toe\n";
    cout << "4. Word Tic-Tac-Toe\n";
    cout << "5. Misere Tic-Tac-Toe\n";
    cout << "6. Diamond Tic-Tac-Toe\n";
    cout << "7. 4x4 Tic-Tac-Toe\n";
    cout << "8. Pyramid Tic-Tac-Toe\n";
    cout << "9. Numerical Tic-Tac-Toe\n";
    cout << "10. Infinity Tic-Tac-Toe\n";
    cout << "11. Memory Tic-Tac-Toe\n";
    cout << "0. Exit\n";
}

int Menu::get_choice() const {
    int choice;
    cout << "Enter choice: ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

void Menu::start_5x5() {
    auto board = make_shared<FiveByFiveBoard>();
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_word() {
    auto board = make_shared<WordTicTacToeBoard>("dic.txt");
    auto ui = make_shared<WordTicTacToeConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_misere() {
    auto board = make_shared<MisereBoard>();
    auto ui = make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_diamond() {
    auto board = make_shared<DiamondBoard>();
    auto ui = make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_pyramid() {
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_numerical() {
    auto board = make_shared<Numerical_Tic_Tac_Toe_Board>();
    auto ui = make_shared<Numerical_Tic_Tac_ToeConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void Menu::start_infinity() {
    auto board = make_shared<InfinityBoard>();
    auto ui = make_shared<InfinityUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Menu::start_memory() {
    auto board = make_shared<MemoryBoard>();
    auto ui = make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Menu::start_4x4() {
    auto board = make_shared<TicTac4Board>();
    auto ui = make_shared<TicTac4ConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Menu::start_sus() {
    auto board = std::make_shared<SUS_Board>();
    auto ui = std::make_shared<SUSConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Menu::start_four_in_a_row() {
    auto board = make_shared<FourInARow_Board>();
    auto ui = make_shared<FourInARowConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}




void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        display();
        choice = get_choice();

        switch (choice) {
            case 1: start_sus(); break;
            case 2: start_four_in_a_row(); break;
            case 3: start_5x5(); break;
            case 4: start_word(); break;
            case 5: start_misere(); break;
            case 6: start_diamond(); break;
            case 7: start_4x4(); break;
            case 8: start_pyramid(); break;
            case 9: start_numerical(); break;
            case 10: start_infinity(); break;
            case 11: start_memory(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Please try again.\n"; break;
        }
    }
}
