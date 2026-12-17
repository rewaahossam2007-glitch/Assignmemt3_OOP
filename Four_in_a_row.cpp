#include "Four_in_a_row.h"
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>

// ==================== FourInARow_Board ====================

FourInARow_Board::FourInARow_Board()
    : bgf::Board<char>(ROWS, COLS, BLANK) {
    move_history_cols_.reserve(ROWS * COLS);
    current = this;
}

int FourInARow_Board::find_lowest_empty_row(int col) const {
    if (col < 0 || col >= COLS) {
        return -1;
    }
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARow_Board::check_direction(int r, int c, int dr, int dc, char sym) const {
    for (int step = 0; step < 4; ++step) {
        int nr = r + step * dr;
        int nc = c + step * dc;
        if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS || board[nr][nc] != sym) {
            return false;
        }
    }
    return true;
}

bool FourInARow_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (sym != 'X' && sym != 'O') {
        return false;
    }

    int row = find_lowest_empty_row(col);
    if (row == -1) {
        return false;
    }

    board[row][col] = sym;
    move_history_cols_.push_back(col);
    ++n_moves;
    return true;
}

bool FourInARow_Board::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= COLS) {
        return false;
    }

    int top_filled_row = -1;
    for (int r = 0; r < ROWS; ++r) {
        if (board[r][col] != BLANK) {
            top_filled_row = r;
            break;
        }
    }

    if (top_filled_row == -1) {
        return false;
    }

    board[top_filled_row][col] = BLANK;
    if (!move_history_cols_.empty() && move_history_cols_.back() == col) {
        move_history_cols_.pop_back();
    }
    --n_moves;
    return true;
}

bool FourInARow_Board::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    static constexpr std::array<std::pair<int, int>, 4> directions = {{
        {0, 1},  
        {1, 0},  
        {1, 1},  
        {1, -1}  
    }};

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] != sym) {
                continue;
            }
            for (const auto& [dr, dc] : directions) {
                if (check_direction(r, c, dr, dc, sym)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool FourInARow_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == ROWS * COLS && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARow_Board::clone() const {
    return std::make_unique<FourInARow_Board>(*this);
}

std::vector<bgf::Move<char>> FourInARow_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    if (sym != 'X' && sym != 'O') {
        sym = (n_moves % 2 == 0) ? 'X' : 'O';
    }

    moves.reserve(COLS);
    for (int c = 0; c < COLS; ++c) {
        int r = find_lowest_empty_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, sym);
        }
    }

    return moves;
}

bool FourInARow_Board::is_lose(const bgf::Player<char>& player) const{
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    FourInARow_Player opponent("", sym == 'X' ? 'O' : 'X', bgf::PlayerType::HUMAN);
    return is_win(opponent);
}
// ==================== FourInARow_Player ====================

FourInARow_Player::FourInARow_Player(std::string name, char symbol, bgf::PlayerType type)
    : bgf::Player<char>(std::move(name), symbol, type) {
}

static int minimax(FourInARow_Board& b, char sym, int depth,
                   int alpha, int beta, int& bestCol) {
    FourInARow_Player me("", sym, bgf::PlayerType::HUMAN);
    char opp = (sym == 'X') ? 'O' : 'X';
    int best = -10000;

    for (int col : {3, 2, 4, 1, 5, 0, 6}) {      
        bgf::Move<char> move(0, col, sym);
        if (!b.update_board(move)) continue;     

        int score = 0;
        int ignored = -1;
        if (b.is_win(me))
            score = 1000 + depth;               
        else if (depth > 1)
            score = -minimax(b, opp, depth - 1, -beta, -alpha, ignored);

        b.undo_move(move);

        if (score > best) {
            best = score;
            bestCol = col;
        }
        alpha = std::max(alpha, score);
        if (alpha >= beta) break;                
    }

    return bestCol == -1 ? 0 : best;            
}

int FourInARow_AI::best_column() const {
    FourInARow_Board copy = *FourInARow_Board::current;  
    int col = -1;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(get_symbol())));
    minimax(copy, sym, 6, -10000, 10000, col);
    return col;
}
// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> "
                  << "3. Smart AI\n>";

        int choice = 1;
        while (!(std::cin >> choice) || (choice < 1 || choice > 3)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        if (choice == 3) {
            return std::make_shared<FourInARow_AI>(name, symbol);
        }
        return std::make_shared<FourInARow_Player>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Symbol: X)", 'X'),
        create_player("Player 2 (Symbol: O)", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << "), enter column (0-6): ";

              
    if (auto ai = dynamic_cast<const FourInARow_AI*>(&player)) {
    return bgf::Move<char>(0, ai->best_column(), player.get_symbol());
    }

    while (!(std::cin >> col) || col < 0 || col >= 7) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter column (0-6): ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}