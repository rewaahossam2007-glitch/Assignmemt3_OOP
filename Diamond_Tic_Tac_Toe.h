#pragma once
#include <vector>
#include <utility>

class DiamondBoard {
private:
    char grid[5][5];
    int moves_count = 0;

    bool in_diamond(int r, int c) const;
    bool has_line(char sym, int len, int skip_dir) const;

public:
    DiamondBoard();
    void reset();
    bool update_cell(int r, int c, char sym);
    bool undo_cell(int r, int c);
    char get_cell(int r, int c) const;
    bool is_full() const;
    bool is_win(char sym) const;
    std::vector<std::pair<int, int>> valid_moves() const;
};