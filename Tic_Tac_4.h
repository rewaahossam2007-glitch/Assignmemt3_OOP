#pragma once

#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory> // for smart ptr
#include <optional>
#include <string>
#include <vector>

using namespace std;

class TicTac4Board : public bgf::Board<char>{//char becuase it is template so must write data type
private:
	static char BLANK = ' '; // static for class not each object
public:
	TicTac4Board();
	
	bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override; for AI
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    
};


class TicTac4MinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;

    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& sim_board, int depth) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    TicTac4MinimaxPlayer(std::string name, char symbol, int depth = 4);
    std::optional<bgf::Move<char>> choose_move() override;
};


class TicTac4ConsoleUI : public bgf::ConsoleUI<char> {
public:
    TicTac4ConsoleUI();

    //to know name and type of players and create them in arr 
	array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	
	//take move from human and return this move (optional beacuase any failure move return nullopt) 
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};









