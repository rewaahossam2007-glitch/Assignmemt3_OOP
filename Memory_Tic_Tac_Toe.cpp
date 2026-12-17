#include "Memory_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>

using namespace std;

//--------------MemoryBoard------------

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != BLANK) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
            return true;
        }
    }

    for (int j = 0; j < 3; ++j) {
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym) {
            return true;
        }
    }

    
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    bgf::Player<char> p1("P1", sym, bgf::PlayerType::HUMAN);
    bgf::Player<char> p2("P2", opp, bgf::PlayerType::HUMAN);

    return !is_win(p1) && !is_win(p2);
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return make_unique<MemoryBoard>(*this);
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }
    return moves;
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> hidden_board(rows, vector<char>(columns, BLANK));
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != BLANK) {
                hidden_board[x][y] = HIDDEN;
            } else {
                hidden_board[x][y] = '.';
            }
        }
    }
    return hidden_board;
}

// ----------------MemoryMinimaxPlayer---------

MemoryMinimaxPlayer::MemoryMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

char MemoryMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int MemoryMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board, int depth) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_p))  return 100 - depth;
    if (sim_board.is_win(opp_p)) return -100 + depth;
    return 0;
}

int MemoryMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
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

optional<bgf::Move<char>> MemoryMinimaxPlayer::choose_move() {
    const bgf::Board<char>* const_b = get_board_ptr();
    if (!const_b) return nullopt;

    auto sim_board = const_b->clone();
    if (!sim_board) return nullopt;

    auto moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    int best_score = -100000;
    optional<bgf::Move<char>> best_move = moves[0];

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

// --------------MemoryConsoleUI------------

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

void MemoryConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char syms[2] = {'X', 'O'};
    const string labels[2] = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<MemoryMinimaxPlayer>(name, syms[i]);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0, y = 0;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row x (0..2) and col y (0..2): ";

    while (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two integers (x y): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}