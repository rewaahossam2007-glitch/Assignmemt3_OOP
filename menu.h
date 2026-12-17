#pragma once

class Menu {
private:
    void display() const;
    int get_choice() const;

    void start_5x5();
    void start_word();
    void start_misere();
    void start_diamond();
    void start_pyramid();
    void start_numerical();
    void start_infinity();
    void start_memory();
    void start_4x4();
    void start_sus();
    void start_four_in_a_row();
public:
    void run();
};
