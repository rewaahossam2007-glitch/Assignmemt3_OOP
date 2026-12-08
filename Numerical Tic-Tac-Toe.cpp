#include "Numerical Tic-Tac-Toe.h"
#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ==================== Numerical_Tic_Tac_Toe_Board ====================

Numerical_Tic_Tac_Toe_Board::Numerical_Tic_Tac_Toe_Board()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool Numerical_Tic_Tac_Toe_Board::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (sym < 1 || sym > 9) {
        return false;
    }

    // الدور الزوجي (0, 2, 4...) للاعب الأول (أرقام فردية)، والفردي (1, 3, 5...) للثاني (أرقام زوجية)
    bool is_first_player = (n_moves % 2 == 0);
    bool is_odd_number = (sym % 2 != 0);
    if (is_first_player != is_odd_number) {
        return false;
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == sym) {
                return false;
            }
        }
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Numerical_Tic_Tac_Toe_Board::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Numerical_Tic_Tac_Toe_Board::is_win(const bgf::Player<int>& player) const {
    auto line_is_15 = [&](int a, int b, int c) -> bool {
        return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
    };

    for (int i = 0; i < 3; ++i) {
        if (line_is_15(board[i][0], board[i][1], board[i][2]) ||
            line_is_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return line_is_15(board[0][0], board[1][1], board[2][2]) ||
           line_is_15(board[0][2], board[1][1], board[2][0]);
}

bool Numerical_Tic_Tac_Toe_Board::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> Numerical_Tic_Tac_Toe_Board::clone() const {
    return std::make_unique<Numerical_Tic_Tac_Toe_Board>(*this);
}

std::vector<bgf::Move<int>> Numerical_Tic_Tac_Toe_Board::get_valid_moves(int /*symbol*/) const {
    std::vector<bgf::Move<int>> moves;
    bool odd_turn = (n_moves % 2 == 0);

    std::vector<int> unused_nums;
    for (int num = (odd_turn ? 1 : 2); num <= 9; num += 2) {
        bool used = false;
        for (int i = 0; i < 3 && !used; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == num) {
                    used = true;
                    break;
                }
            }
        }
        if (!used) {
            unused_nums.push_back(num);
        }
    }

    moves.reserve((9 - n_moves) * unused_nums.size());
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for (int num : unused_nums) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }

    return moves;
}

// ==================== Numerical_Tic_Tac_Toe_Player ====================

Numerical_Tic_Tac_Toe_Player::Numerical_Tic_Tac_Toe_Player(
    std::string name, int symbol, bgf::PlayerType type)
    : bgf::Player<int>(std::move(name), symbol, type) {
}

// ==================== NumericalMinimaxPlayer ====================

int NumericalMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 1) ? 2 : 1;
}

int NumericalMinimaxPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<int> probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(probe)) {
        // لو is_maximizing == true يعني الخصم لسه لاعب وكسب؛ لو false يبقى إحنا اللي كسبنا
        return is_maximizing ? (depth - 10) : (10 - depth);
    }

    if (sim_board.is_draw(probe)) {
        return 0;
    }

    // حد أقصى للعمق عشان الاستجابة تفضل سريعة في أول اللعبة
    if (depth >= 5) {
        return 0;
    }

    auto valid_moves = sim_board.get_valid_moves(this->symbol);
    if (valid_moves.empty()) {
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : valid_moves) {
            if (sim_board.update_board(move)) {
                best = std::max(best, minimax(sim_board, depth + 1, false));
                sim_board.undo_move(move);
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : valid_moves) {
            if (sim_board.update_board(move)) {
                best = std::min(best, minimax(sim_board, depth + 1, true));
                sim_board.undo_move(move);
            }
        }
        return best;
    }
}

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        if (sim_board->update_board(move)) {
            int score = minimax(*sim_board, 0, false);
            sim_board->undo_move(move);

            if (score > best_score) {
                best_score = score;
                best_move = move;
            }
        }
    }

    return best_move;
}

// ==================== NumericalConsoleUI ====================

Numerical_Tic_Tac_ToeConsoleUI::Numerical_Tic_Tac_ToeConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> Numerical_Tic_Tac_ToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> Numerical_Tic_Tac_ToeConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    std::cout << "\n" << player.get_name()
              << ", enter x (0-2), y (0-2), and number (1-9): ";

    while (!(std::cin >> x >> y >> num) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2 ||
           num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2), and number (1-9): ";
    }

    return bgf::Move<int>(x, y, num);
}