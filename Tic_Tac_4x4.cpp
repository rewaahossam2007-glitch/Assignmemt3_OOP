#include "Tic_Tac_4x4.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

using namespace std;

TicTac4Board::TicTac4Board()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O'; board[0][2] = 'O'; board[3][1] = 'O'; board[3][3] = 'O';
    board[0][1] = 'X'; board[0][3] = 'X'; board[3][0] = 'X'; board[3][2] = 'X';
}

bool TicTac4Board::update_board(const bgf::Move<char>& move) {
    auto fx_opt = move.get_from_x();
    auto fy_opt = move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if (!fx_opt || !fy_opt) return false;
    int fx = *fx_opt;
    int fy = *fy_opt;

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }
    if (board[fx][fy] != sym || board[tx][ty] != BLANK) {
        return false;
    }

    int dx = abs(tx - fx);
    int dy = abs(ty - fy);
    if ((dx == 1 && dy == 0) || (dx == 0 && dy == 1)) {
        board[tx][ty] = sym;
        board[fx][fy] = BLANK;
        ++n_moves;
        return true;
    }
    return false;
}

bool TicTac4Board::undo_move(const bgf::Move<char>& move) {
    auto fx_opt = move.get_from_x();
    auto fy_opt = move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();

    if (!fx_opt || !fy_opt) return false;
    int fx = *fx_opt;
    int fy = *fy_opt;

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;

    board[fx][fy] = move.get_symbol();
    board[tx][ty] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool TicTac4Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) {
                return true;
            }
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s) {
                return true;
            }
        }
    }

    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) {
                return true;
            }
        }
    }

    for (int i = 0; i <= 1; ++i) {
        for (int j = 2; j <= 3; ++j) {
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s) {
                return true;
            }
        }
    }

    return false;
}

bool TicTac4Board::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }

    int max_move = 50;
    return n_moves >= max_move;
}

unique_ptr<bgf::Board<char>> TicTac4Board::clone() const {
    return make_unique<TicTac4Board>(*this);
}

vector<bgf::Move<char>> TicTac4Board::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol) continue;

            for (int dir = 0; dir < 4; ++dir) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK) {
                    moves.emplace_back(nx, ny, symbol, x, y);
                }
            }
        }
    }
    return moves;
}

TicTac4MinimaxPlayer::TicTac4MinimaxPlayer(string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

char TicTac4MinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int TicTac4MinimaxPlayer::evaluate(const bgf::Board<char>& b, int depth) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(ai_p))  return 100 - depth;
    if (b.is_win(opp_p)) return -100 + depth;
    return 0;
}

int TicTac4MinimaxPlayer::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(ai_p) || b.is_win(opp_p) || b.is_draw(ai_p) || depth >= max_depth) {
        return evaluate(b, depth);
    }

    char turn_sym = is_max ? symbol : opponent_symbol();
    auto moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) return evaluate(b, depth);

    if (is_max) {
        int best = -100000;
        for (const auto& m : moves) {
            if (!b.update_board(m)) continue;
            int score = minimax(b, depth + 1, false);
            b.undo_move(m);
            if (score > best) best = score;
        }
        return best;
    } else {
        int best = 100000;
        for (const auto& m : moves) {
            if (!b.update_board(m)) continue;
            int score = minimax(b, depth + 1, true);
            b.undo_move(m);
            if (score < best) best = score;
        }
        return best;
    }
}

optional<bgf::Move<char>> TicTac4MinimaxPlayer::choose_move() {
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

TicTac4ConsoleUI::TicTac4ConsoleUI() : bgf::ConsoleUI<char>(4) {}

array<shared_ptr<bgf::Player<char>>, 2> TicTac4ConsoleUI::setup_players() {
    auto create_player = [this](string label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return make_shared<TicTac4MinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> TicTac4ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter from x and from y and to x and to y (0 to 3): ";

    while (!(cin >> fx >> fy >> tx >> ty) || fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
           tx < 0 || tx > 3 || ty < 0 || ty > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}