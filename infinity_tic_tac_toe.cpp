#include "infinity_tic_tac_toe.h"
#include <iostream>

using namespace std;

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, '.') {}

bool InfinityBoard::checkRows(char sym) const {
    for (int r = 0; r < 3; r++) {
        if (board[r][0] == sym && board[r][1] == sym && board[r][2] == sym) {
            return true;
        }
    }
    return false;
}

bool InfinityBoard::checkCols(char sym) const {
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == sym && board[1][c] == sym && board[2][c] == sym) {
            return true;
        }
    }
    return false;
}

bool InfinityBoard::checkDiags(char sym) const {
    bool mainDiag = (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym);
    bool antiDiag = (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym);
    return mainDiag || antiDiag;
}

bool InfinityBoard::lineWinsFor(int r, int c, char sym) const {
    if (!in_bounds(r, c) || board[r][c] != emptySign) {
        return false;
    }

    // نجرب نحط الرمز مؤقتاً ونشوف هل يعمل 3 متتاليين، ثم نرجعه فاضي
    const_cast<InfinityBoard*>(this)->board[r][c] = sym;
    bool win = checkRows(sym) || checkCols(sym) || checkDiags(sym);
    const_cast<InfinityBoard*>(this)->board[r][c] = emptySign;
    return win;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c)) {
        return false;
    }
    if (board[r][c] != emptySign) {
        return false;
    }

    board[r][c] = sym;
    history.push_back({r, c});
    n_moves++;

    if (n_moves > 6 && !history.empty()) {
        int oldR = history[0].first;
        int oldC = history[0].second;
        history.erase(history.begin());
        board[oldR][oldC] = emptySign;
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    return checkRows(sym) || checkCols(sym) || checkDiags(sym);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == emptySign) {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

SmartBot::SmartBot(string name, char sym)
    : bgf::Player<char>(name, sym, bgf::PlayerType::AI) {}

optional<bgf::Move<char>> SmartBot::choose_move() {
    const auto* infBoard = dynamic_cast<const InfinityBoard*>(boardPtr);
    if (!infBoard) {
        return nullopt;
    }

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    vector<bgf::Move<char>> moves = infBoard->get_valid_moves(me);
    if (moves.empty()) {
        return nullopt;
    }

    // 1. لو في حركة تكسبني فوراً العبها
    for (const auto& m : moves) {
        if (infBoard->lineWinsFor(m.get_x(), m.get_y(), me)) {
            return m;
        }
    }

    // 2. لو الخصم عنده حركة فوز فورية اقفلها عليه
    for (const auto& m : moves) {
        if (infBoard->lineWinsFor(m.get_x(), m.get_y(), opp)) {
            return m;
        }
    }

    // 3. جرب السنتر (1, 1) لو متاح
    for (const auto& m : moves) {
        if (m.get_x() == 1 && m.get_y() == 1) {
            return m;
        }
    }

    // 4. وإلا خد أول حركة متاحة
    return moves[0];
}

InfinityUI::InfinityUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");
    if (type1 == bgf::PlayerType::RANDOM) {
        players[0] = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    } else if (type1 == bgf::PlayerType::AI) {
        players[0] = make_shared<SmartBot>(name1, 'X');
    } else {
        players[0] = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");
    if (type2 == bgf::PlayerType::RANDOM) {
        players[1] = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    } else if (type2 == bgf::PlayerType::AI) {
        players[1] = make_shared<SmartBot>(name2, 'O');
    } else {
        players[1] = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }

    return players;
}

optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
    cin >> r >> c;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}