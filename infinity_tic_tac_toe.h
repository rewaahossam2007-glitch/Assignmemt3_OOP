#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

using namespace std;

class InfinityBoard : public bgf::Board<char> {
private:
    char emptySign = '.';
    vector<pair<int, int>> history;

    bool checkRows(char sym) const;
    bool checkCols(char sym) const;
    bool checkDiags(char sym) const;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool lineWinsFor(int r, int c, char sym) const;
};

class SmartBot : public bgf::Player<char> {
public:
    SmartBot(string name, char sym);
    optional<bgf::Move<char>> choose_move() override;
};

class InfinityUI : public bgf::ConsoleUI<char> {
public:
    InfinityUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};