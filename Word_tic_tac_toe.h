#ifndef WORD_TIC_TAC_TOE_H
#define WORD_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

class WordTicTacToeBoard : public bgf::Board<char> {
private:
    std::set<std::string> dictionary;

    static std::string to_upper(std::string s);
    void load_dictionary(const std::string& filename);
    bool is_valid_word(char a, char b, char c) const;
    bool has_winning_word() const;

public:
    explicit WordTicTacToeBoard(const std::string& dict_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordSmartAI : public bgf::Player<char> {
public:
    WordSmartAI(std::string name, char sym)
        : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override;
};

class WordTicTacToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordTicTacToeConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
