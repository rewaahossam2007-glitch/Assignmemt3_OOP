#include <iostream>
#include <algorithm>
#include "Misere_Tic_Tac_Toe.h"
using namespace std;
MisereBoard::MisereBoard() { 
    reset(); 
}
void MisereBoard::reset() { // initialize the board
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            grid[r][c] = '.'; // empty
    moves_count = 0; // zero moves
}

bool MisereBoard::update_cell(int r, int c, char sym) {
    if (r < 0 || r >= 3 || c < 0 || c >= 3 || grid[r][c] != '.') // from 0 to 2
    return false;
    grid[r][c] = sym;
    ++moves_count;
    return true;
}

bool MisereBoard::undo_cell(int r, int c) { // check
    if (r < 0 || r >= 3 || c < 0 || c >= 3 || grid[r][c] == '.')
    return false;
    grid[r][c] = '.';
    --moves_count;
    return true;
}

char MisereBoard::get_cell(int r, int c) const { // return the box code
    if (r < 0 || r >= 3 || c < 0 || c >= 3)
    return '.';
    return grid[r][c];
}

bool MisereBoard::is_full() const { return moves_count >= 9; }

bool MisereBoard::has_three(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (grid[i][0] == sym && grid[i][1] == sym && grid[i][2] == sym) //check
        return true;
        if (grid[0][i] == sym && grid[1][i] == sym && grid[2][i] == sym) 
        return true;
    }
    return (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym) ||
           (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym);
}

std::vector<std::pair<int, int>> MisereBoard::valid_moves() const {
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (grid[r][c] == '.') moves.emplace_back(r, c);
    return moves;
}

MisereAI::MisereAI(char ai_symbol, char opponent_symbol)
    : ai_sym(ai_symbol), opp_sym(opponent_symbol) {}

int MisereAI::minimax(MisereBoard& b, int depth, bool is_max) const { // 3 lose
    if (b.has_three(opp_sym)) 
    return 10 - depth; 
    if (b.has_three(ai_sym))  
    return depth - 10;  
    if (b.is_full())          
    return 0;           

    auto moves = b.valid_moves();
    if (is_max) {
        int best = -1000;
        for (auto [r, c] : moves) {
            b.update_cell(r, c, ai_sym);
            best = std::max(best, minimax(b, depth + 1, false));
            b.undo_cell(r, c);
        }
        return best;
    } else {
        int best = 1000;
        for (auto [r, c] : moves) {
            b.update_cell(r, c, opp_sym);
            best = std::min(best, minimax(b, depth + 1, true));
            b.undo_cell(r, c);
        }
        return best;
    }
}

bool MisereAI::best_move(MisereBoard& b, int& out_r, int& out_c) const {
    auto moves = b.valid_moves();
    if (moves.empty()) 
    return false;

    int best_score = -1000;
    out_r = moves[0].first;
    out_c = moves[0].second;

    for (auto [r, c] : moves) {
        b.update_cell(r, c, ai_sym);
        int score = minimax(b, 0, false);
        b.undo_cell(r, c);
        if (score > best_score) {
            best_score = score;
            out_r = r;
            out_c = c;
        }
    }
    return b.update_cell(out_r, out_c, ai_sym); // return the result
}