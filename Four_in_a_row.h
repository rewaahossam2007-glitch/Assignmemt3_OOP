#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInARow_Board : public bgf::Board<char> {
private:
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;
    static constexpr char BLANK = ' ';

    std::vector<int> move_history_cols_;

    int find_lowest_empty_row(int col) const;
    bool check_direction(int r, int c, int dr, int dc, char sym) const;

public:
    FourInARow_Board();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    static inline const FourInARow_Board* current = nullptr; 

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARow_Player : public bgf::Player<char> {
public:
    FourInARow_Player(std::string name, char symbol, bgf::PlayerType type);
};

class FourInARow_AI : public bgf::Player<char> {
public:
    FourInARow_AI(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::HUMAN) {}

    int best_column() const;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};