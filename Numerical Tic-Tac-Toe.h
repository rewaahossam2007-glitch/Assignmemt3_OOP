#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Numerical_Tic_Tac_Toe_Board : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

public:
    Numerical_Tic_Tac_Toe_Board();
    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class Numerical_Tic_Tac_Toe_Player : public bgf::Player<int> {
public:
    Numerical_Tic_Tac_Toe_Player(std::string name, int symbol, bgf::PlayerType type);
};

class NumericalMinimaxPlayer : public Numerical_Tic_Tac_Toe_Player {
private:
    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;

public:
    NumericalMinimaxPlayer(std::string name, int symbol)
        : Numerical_Tic_Tac_Toe_Player(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<int>> choose_move() override;
};

class Numerical_Tic_Tac_ToeConsoleUI : public bgf::ConsoleUI<int> {
public:
    Numerical_Tic_Tac_ToeConsoleUI();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};

