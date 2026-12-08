#ifndef MENU_H
#define MENU_H

#include "BoardGame_Framework.h"
#include "Numerical_Tic_Tac_Toe.h"
#include "infinity_tic_tac_toe.h"

class Menu {
public:
    Menu() = default;
    void run();

private:
    void display() const;
    int get_choice() const;
    void start_numerical();
    void start_infinity();
};

#endif