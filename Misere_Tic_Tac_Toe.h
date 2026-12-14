#pragma once
#include <vector>
#include <utility>

class MisereBoard {
private:
    char grid[3][3];
    int moves_count = 0;

public:
    MisereBoard();
    void reset();
    bool update_cell(int r, int c, char sym);
    bool undo_cell(int r, int c);
    char get_cell(int r, int c) const;
    bool is_full() const;
    bool has_three(char sym) const; 
    std::vector<std::pair<int, int>> valid_moves() const;
};

class MisereAI {
private:
    char ai_sym;
    char opp_sym;
    int minimax(MisereBoard& b, int depth, bool is_max) const;

public:
    MisereAI(char ai_symbol, char opponent_symbol);
    bool best_move(MisereBoard& b, int& out_r, int& out_c) const;
};