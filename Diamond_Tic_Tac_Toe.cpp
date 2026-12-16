#include "Diamond_Tic_Tac_Toe.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLOCKED) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (in_diamond(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}
bool DiamondBoard::in_diamond(int r, int c) const {
    if (!in_bounds(r, c)) 
    return false;
    int dr = std::abs(r - 2);
    int dc = std::abs(c - 2);
    return (dr + dc) <= 2;
}
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_diamond(r, c) || board[r][c] != BLANK) {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_diamond(r, c) || board[r][c] == BLANK || board[r][c] == BLOCKED) {
        return false;
    }

    board[r][c] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::has_line(char sym, int len, int skip_dir) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int d = 0; d < 4; ++d) {
        if (d == skip_dir) continue;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                int count = 0;
                while (count < len) {
                    int nr = r + count * dr[d];
                    int nc = c + count * dc[d];
                    if (!in_diamond(nr, nc) || board[nr][nc] != sym) {
                        break;
                    }
                    ++count;
                }
                if (count == len) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int d = 0; d < 4; ++d) {
        if (has_line(sym, 3, d) && has_line(sym, 4, d)) {
            return true;
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    // 13 valid cells inside the 5x5 diamond
    return n_moves >= 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(13);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (in_diamond(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::evaluate_board(const bgf::Board<char>& sim_board) const {
    int score = 0;
    char opp = opponent_symbol();

    for (int r = 0; r < sim_board.get_rows(); ++r) {
        for (int c = 0; c < sim_board.get_columns(); ++c) {
            char cell = sim_board.get_cell(r, c);
            if (cell == '#' || cell == '.') 
            continue;

            int centrality = 4 - (std::abs(r - 2) + std::abs(c - 2));
            if (cell == this->symbol) {
                score += std::max(1, centrality) * 3;
            }
            else if (cell == opp) {
                score -= std::max(1, centrality) * 3;
            }
        }
    }
    return score;
}
int DiamondAIPlayer::alphabeta(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return evaluate_board(sim_board);

    if (is_maximizing) {
        int max_eval = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int eval = alphabeta(sim_board, depth + 1, alpha, beta, false);
            sim_board.undo_move(move);

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return max_eval;
    }
    else {
        int min_eval = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int eval = alphabeta(sim_board, depth + 1, alpha, beta, true);
            sim_board.undo_move(move);

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}
std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = candidates[0];

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = alphabeta(*sim_board, 0, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4 inside diamond): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}