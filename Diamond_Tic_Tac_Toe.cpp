#include "Diamond_Tic_Tac_Toe.h"

DiamondBoard::DiamondBoard() { 
    reset();
}
void DiamondBoard::reset() { // move count
    moves_count = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (in_diamond(r, c)) { 
                grid[r][c] = '.';
            } else {
                grid[r][c] = '#';
            }
        }
    }
}
bool DiamondBoard::in_diamond(int r, int c) const { //check distance from center (2,2)
    int dr = (r >= 2) ? (r - 2) : (2 - r);
    int dc = (c >= 2) ? (c - 2) : (2 - c);
    return (dr + dc) <= 2;
}
bool DiamondBoard::update_cell(int r, int c, char sym) { //check the bounds and diamond and currently empty
    if (r < 0 || r >= 5 || c < 0 || c >= 5) 
       return false;
    if (!in_diamond(r, c) || grid[r][c] != '.') 
       return false;
    grid[r][c] = sym;
    ++moves_count;
    return true;
}
bool DiamondBoard::undo_cell(int r, int c) { // move back '.'
    if (r < 0 || r >= 5 || c < 0 || c >= 5) 
       return false;
    if (!in_diamond(r, c) || grid[r][c] == '.') 
       return false;
    grid[r][c] = '.';
    --moves_count;
    return true;
}
char DiamondBoard::get_cell(int r, int c) const { //return
    if (r < 0 || r >= 5 || c < 0 || c >= 5) 
       return '#';
    return grid[r][c];
}
bool DiamondBoard::is_full() const {
    return moves_count >= 13;
}
bool DiamondBoard::has_line(char sym, int len, int skip_dir) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int d = 0; d < 4; ++d) {
        if (d == skip_dir) continue;
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                int count = 0;
                while (count < len) {
                    int nr = r + count * dr[d];
                    int nc = c + count * dc[d];
                    if (nr < 0 || nr >= 5 || nc < 0 || nc >= 5) 
                    break;
                    if (!in_diamond(nr, nc) || grid[nr][nc] != sym) 
                    break;
                    ++count;
                }
                if (count == len) return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_win(char sym) const {
    for (int d = 0; d < 4; ++d) {
        if (has_line(sym, 3, -1) && has_line(sym, 4, d)) {
            return true;
        }
    }
    return false;
}
std::vector<std::pair<int, int>> DiamondBoard::valid_moves() const { \\ collect all empty valid coordinates
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (in_diamond(r, c) && grid[r][c] == '.') {
                moves.emplace_back(r, c);
            }
        }
    }
    return moves;
}