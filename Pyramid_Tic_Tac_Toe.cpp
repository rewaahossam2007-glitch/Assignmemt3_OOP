#include "Pyramid_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>

using namespace std;

// ----------------PyramidBoard------------


PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, VOID_CELL) {
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_pyramid_cell(x, y)) {
                board[x][y] = BLANK;
            }
        }
    }
}

bool PyramidBoard::is_pyramid_cell(int x, int y) const {
    if (!in_bounds(x, y)) return false;
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    if (x == 2) return y >= 0 && y <= 4;
    return false;
}

bool PyramidBoard::has_three_in_line(char sym) const {
    static const int lines[7][3][2] = {
        // Horizontal lines
        {{1, 1}, {1, 2}, {1, 3}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{2, 1}, {2, 2}, {2, 3}},
        {{2, 2}, {2, 3}, {2, 4}},
        
        // Vertical line
        {{0, 2}, {1, 2}, {2, 2}},
        
		// Diagonals
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == sym &&
            board[line[1][0]][line[1][1]] == sym &&
            board[line[2][0]][line[2][1]] == sym) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_pyramid_cell(x, y)){
    	return false;
	} 
    if (board[x][y] != BLANK){
	    return false;
	}
    if (sym != 'X' && sym != 'O') {
    	return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}



bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return !has_three_in_line(sym) && !has_three_in_line(opp);
}



//****for ai
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_pyramid_cell(x, y)) return false;
    if (board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

//make a copy to test
unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return make_unique<PyramidBoard>(*this);
}


//for ai and random
vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_pyramid_cell(x, y) && board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }
    return moves;
}



// --------------PyramidMinimaxPlayer----------
PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board, int depth) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_p))  return 100 - depth;
    if (sim_board.is_win(opp_p)) return -100 + depth;
    return 0;
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_p) || sim_board.is_win(opp_p) || sim_board.is_draw(ai_p)) {
        return evaluate(sim_board, depth);
    }

    char turn_sym = is_maximizing ? symbol : opponent_symbol();
    auto moves = sim_board.get_valid_moves(turn_sym);
    if (moves.empty()) return evaluate(sim_board, depth);

    if (is_maximizing) {
        int best = -100000;
        for (const auto& m : moves) {
            if (!sim_board.update_board(m)) continue;
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(m);
            if (score > best) best = score;
        }
        return best;
    } else {
        int best = 100000;
        for (const auto& m : moves) {
            if (!sim_board.update_board(m)) continue;
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(m);
            if (score < best) best = score;
        }
        return best;
    }
}

optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* const_b = get_board_ptr();
    if (!const_b) return std::nullopt;

    auto sim_board = const_b->clone();
    if (!sim_board) return std::nullopt;

    auto moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    std::optional<bgf::Move<char>> best_move = moves[0];

    for (const auto& m : moves) {
        if (!sim_board->update_board(m)) continue;
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}



//-------------PyramidConsoleUI----------
PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.size() < 3 || matrix[0].size() < 5 || matrix[1].size() < 5 || matrix[2].size() < 5) {
        return;
    }

    auto cell_str = [](char c) -> char {
        return (c == ' ') ? '.' : c;
    };

    cout << "\n"
         << "        [" << cell_str(matrix[0][2]) << "]\n"
         << "    [" << cell_str(matrix[1][1]) << "] [" << cell_str(matrix[1][2]) << "] [" << cell_str(matrix[1][3]) << "]\n"
         << "[" << cell_str(matrix[2][0]) << "] [" << cell_str(matrix[2][1]) << "] [" << cell_str(matrix[2][2]) << "] [" << cell_str(matrix[2][3]) << "] [" << cell_str(matrix[2][4]) << "]\n";
}


array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char syms[2] = {'X', 'O'};
    const string labels[2] = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<PyramidMinimaxPlayer>(name, syms[i]);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}



std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0, y = 0;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row x (0..2) and col y (0..4): ";

    while (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two integers (x y): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}