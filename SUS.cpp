#include "SUS.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace {

char opposite_symbol(char sym) {
    return (sym == 'S') ? 'U' : 'S';
}

int count_sus_sequences(const std::vector<std::vector<char>>& b, int x, int y) {
    int count = 0;

    if (b[x][0] == 'S' && b[x][1] == 'U' && b[x][2] == 'S') {
        ++count;
    }

    if (b[0][y] == 'S' && b[1][y] == 'U' && b[2][y] == 'S') {
        ++count;
    }

    if (x == y && b[0][0] == 'S' && b[1][1] == 'U' && b[2][2] == 'S') {
        ++count;
    }

    if (x + y == 2 && b[0][2] == 'S' && b[1][1] == 'U' && b[2][0] == 'S') {
        ++count;
    }

    return count;
}

} // namespace

// ==================== SUS_Board ====================

SUS_Board::SUS_Board()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUS_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (x < 0 || x >= 3 || y < 0 || y >= 3) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (sym != 'S' && sym != 'U') {
        return false;
    }

    char expected_sym = (n_moves % 2 == 0) ? 'S' : 'U';
    if (sym != expected_sym) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    int gained = count_sus_sequences(board, x, y);
    if (sym == 'S') {
        s_score_ += gained;
    } else {
        u_score_ += gained;
    }

    history_.push_back({x, y, sym, gained});
    return true;
}

bool SUS_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] == BLANK) {
        return false;
    }

    char sym = board[x][y];
    int gained = 0;

    if (!history_.empty() && history_.back().x == x && history_.back().y == y) {
        gained = history_.back().points_gained;
        history_.pop_back();
    } else {
        gained = count_sus_sequences(board, x, y);
    }

    if (sym == 'S') {
        s_score_ -= gained;
    } else if (sym == 'U') {
        u_score_ -= gained;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }

    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    if (sym == 'S') {
        return s_score_ > u_score_;
    }
    if (sym == 'U') {
        return u_score_ > s_score_;
    }
    return false;
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 9 && s_score_ == u_score_;
}

bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }

    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    if (sym == 'S') {
        return s_score_ < u_score_;
    }
    if (sym == 'U') {
        return u_score_ < s_score_;
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> SUS_Board::clone() const {
    return std::make_unique<SUS_Board>(*this);
}

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));

    if (sym != 'S' && sym != 'U') {
        sym = (n_moves % 2 == 0) ? 'S' : 'U';
    }

    moves.reserve(9 - n_moves);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, sym);
            }
        }
    }

    return moves;
}

// ==================== SUS_Player ====================

SUS_Player::SUS_Player(std::string name, char symbol, bgf::PlayerType type)
    : bgf::Player<char>(std::move(name), symbol, type) {
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "3. Smart AI\n> ";

        int choice = 1;
        while (!(std::cin >> choice) || (choice < 1 || choice > 3)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (choice == 3) {
            return std::make_shared<SUS_SmartAIPlayer>(name, symbol);
        }
        return std::make_shared<SUS_Player>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Symbol: S)", 'S'),
        create_player("Player 2 (Symbol: U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << "), enter x (0-2) and y (0-2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2) and y (0-2): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// ==================== SUS_SmartAIPlayer ====================

SUS_SmartAIPlayer::SUS_SmartAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int SUS_SmartAIPlayer::evaluate(const SUS_Board& board, char ai_symbol) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(ai_symbol)));
    int diff = board.get_s_score() - board.get_u_score();
    return (sym == 'S') ? diff : -diff;
}

int SUS_SmartAIPlayer::minimax(SUS_Board& board, int depth, int alpha, int beta,
                             bool maximizing, char ai_symbol, char current_symbol) const {
    auto moves = board.get_valid_moves(current_symbol);
    if (depth == 0 || moves.empty()) {
        return evaluate(board, ai_symbol);
    }

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            if (!board.update_board(move)) {
                continue;
            }
            int score = minimax(board, depth - 1, alpha, beta,
                                false, ai_symbol, opposite_symbol(current_symbol));
            board.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            if (!board.update_board(move)) {
                continue;
            }
            int score = minimax(board, depth - 1, alpha, beta,
                                true, ai_symbol, opposite_symbol(current_symbol));
            board.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SUS_SmartAIPlayer::choose_move() {
    const auto* base_board = this->get_board_ptr();
    const auto* sus_board = dynamic_cast<const SUS_Board*>(base_board);
    if (!sus_board) {
        return std::nullopt;
    }

    SUS_Board sim_board = *sus_board;
    

    char current_sym = (sim_board.get_n_moves() % 2 == 0) ? 'S' : 'U';
    auto moves = sim_board.get_valid_moves(current_sym);

    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();
    constexpr int max_depth = 6;

    for (const auto& move : moves) {
        if (!sim_board.update_board(move)) {
            continue;
        }
        int score = minimax(sim_board, max_depth - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(),
                            false, current_sym, opposite_symbol(current_sym));
        sim_board.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}