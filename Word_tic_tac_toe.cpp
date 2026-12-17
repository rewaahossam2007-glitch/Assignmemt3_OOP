#include "Word_Tic_Tac_Toe.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
using namespace std;

WordTicTacToeBoard::WordTicTacToeBoard(const string& dict_file)
    : bgf::Board<char>(3, 3, '.') {
    load_dictionary(dict_file);
}

string WordTicTacToeBoard::to_upper(string s) {
    for (char& ch : s) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return s;
}

void WordTicTacToeBoard::load_dictionary(const string& filename) {
    ifstream file(filename);
    string word;
    while (file >> word) {
        word = to_upper(word);
        if (word.size() == 3) {
            dictionary.insert(word);
        }
    }
}

bool WordTicTacToeBoard::is_valid_word(char a, char b, char c) const {
    if (a == '.' || b == '.' || c == '.') return false;

    string word;
    word.push_back(a);
    word.push_back(b);
    word.push_back(c);
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToeBoard::has_winning_word() const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2])) return true;
        if (is_valid_word(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (is_valid_word(board[0][0], board[1][1], board[2][2])) return true;
    if (is_valid_word(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != '.') return false;
    if (letter < 'A' || letter > 'Z') return false;

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_word();
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 9 && !has_winning_word();
}

vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == '.') {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    moves.emplace_back(r, c, ch);
                }
            }
        }
    }
    return moves;
}

optional<bgf::Move<char>> WordSmartAI::choose_move() {
    auto* b_ptr = get_board_ptr();
    if (!b_ptr) return nullopt;

    auto moves = b_ptr->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    bgf::Player<char> self_p(name, symbol, bgf::PlayerType::AI);
    for (const auto& m : moves) {
        auto copy = b_ptr->clone();
        if (copy && copy->update_board(m) && copy->is_win(self_p)) {
            return m;
        }
    }

    for (const auto& m : moves) {
        if (m.get_x() == 1 && m.get_y() == 1 && m.get_symbol() == 'E') {
            return m;
        }
    }
    return moves.front();
}

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> WordTicTacToeConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char syms[2] = {'1', '2'};
    const string labels[2] = {"Player 1", "Player 2"};

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<WordSmartAI>(name, syms[i]);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> WordTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    cout << player.get_name() << ", enter row (0-2), column (0-2), and a letter (A-Z): ";
    if (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, letter);
}
