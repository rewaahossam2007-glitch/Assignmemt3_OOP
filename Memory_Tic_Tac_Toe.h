#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

//----------Memory Tic-Tac-Toe---------
class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '*';
    static constexpr int MAX_MOVES = 9;

public:

    MemoryBoard();
    
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    vector<vector<char>> get_display_matrix() const override;
};



class MemoryMinimaxPlayer : public bgf::Player<char> {
private:
    
    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& sim_board, int depth) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    
    MemoryMinimaxPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};


class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    
    MemoryConsoleUI();
    
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};