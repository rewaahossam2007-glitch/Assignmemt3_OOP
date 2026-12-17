#include "Tic_Tac_Toe_5x5.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, '.') {}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym &&
                board[r][c + 1] == sym &&
                board[r][c + 2] == sym) {
                count++;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c] == sym &&
                board[r + 2][c] == sym) {
                count++;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym) {
                count++;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c - 1] == sym &&
                board[r + 2][c - 2] == sym) {
                count++;
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= 24) return false;

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != '.') return false;

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char sym = player.get_symbol();
    char other = (sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(sym) > count_three_in_a_row(other);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    return count_three_in_a_row('X') == count_three_in_a_row('O');
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == '.') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

int FiveByFiveSmartAI::heuristic(const vector<vector<char>>& b) const {
    auto count_lines = [&](char s) {
        int cnt = 0;
        for (int r = 0; r < 5; ++r)
            for (int c = 0; c <= 2; ++c)
                if (b[r][c] == s && b[r][c + 1] == s && b[r][c + 2] == s) ++cnt;
        for (int r = 0; r <= 2; ++r)
            for (int c = 0; c < 5; ++c)
                if (b[r][c] == s && b[r + 1][c] == s && b[r + 2][c] == s) ++cnt;
        for (int r = 0; r <= 2; ++r)
            for (int c = 0; c <= 2; ++c)
                if (b[r][c] == s && b[r + 1][c + 1] == s && b[r + 2][c + 2] == s) ++cnt;
        for (int r = 0; r <= 2; ++r)
            for (int c = 2; c < 5; ++c)
                if (b[r][c] == s && b[r + 1][c - 1] == s && b[r + 2][c - 2] == s) ++cnt;
        return cnt;
    };
    return count_lines(symbol) - count_lines(opp_sym());
}

optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    auto* b_ptr = get_board_ptr();
    if (!b_ptr) return nullopt;

    auto moves = b_ptr->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    auto matrix = b_ptr->get_board_matrix();
    int best_score = -1000000;
    optional<bgf::Move<char>> best_move = moves[0];

    for (const auto& m : moves) {
        int r = m.get_x(), c = m.get_y();
        matrix[r][c] = symbol;
        int score = heuristic(matrix) * 10 - (abs(r - 2) + abs(c - 2));
        matrix[r][c] = '.';

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char syms[2] = {'X', 'O'};
    const string labels[2] = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<FiveByFiveSmartAI>(name, syms[i]);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
