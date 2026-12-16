#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUS_Board : public bgf::Board<char> {
private:
    struct MoveRecord {
        int x;
        int y;
        char symbol;
        int points_gained;
    };

    static constexpr char BLANK = ' ';
    int s_score_ = 0;
    int u_score_ = 0;
    std::vector<MoveRecord> history_;

public:
    SUS_Board();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    int get_s_score() const { return s_score_; }
    int get_u_score() const { return u_score_; }

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SUS_Player : public bgf::Player<char> {
public:
    SUS_Player(std::string name, char symbol, bgf::PlayerType type);
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class SUS_SmartAIPlayer : public bgf::Player<char> {
public:
    SUS_SmartAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int minimax(SUS_Board& board, int depth, int alpha, int beta,
                bool maximizing, char ai_symbol, char current_symbol) const;
    int evaluate(const SUS_Board& board, char ai_symbol) const;
};


