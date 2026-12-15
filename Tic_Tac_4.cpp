#include "XO_Game.h"
#include <algorithm>
#include <iostream>
#include <cmath>
#include <limits> // for minimax and to clear cin if wrong data type


// -----------Tic Tac board----------

TicTac4Board::TicTac4Board()
    : bgf::Board<char>(4, 4, BLANK) { // we build base class first before child{} using this way
	
	// construct default child
	board[0][0] = 'O' ; board[0][2] = 'O' ; board[3][1] = 'O' ; board[3][3] = 'O' ;
	board[0][1] = 'X' ; board[0][3] = 'X' ; board[3][0] = 'X' ; board[3][2] = 'X' ;
}

bool TicTac4Board::update_board(const bgf::Move<char>& move) {
    
	int fx = move.get_from_x();
    int fy = move.get_ftom_y();
	int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    //⁄·‘« ·Ê »—« «·ÕœÊœ «Ê ›Ï —„“ ›Ï «·„ﬂ«‰ œ«
	if (!in_bounds(fx, fy) || !in_bounds(tx, ty) ) {
        return false;
    }
    //·«“„ «··Ï »‰ﬁ· „‰Â« ÌﬂÊ‰ ›ÌÂ« —„“ Ê«··Ï »‰ﬁ· ·ÌÂ«  ﬂÊ‰ ›«÷ÌÂ
    if (board[fx][fy] != sym || board[tx][ty] != Blank ) {
        return false;
    }

    //«·„”«›Â «··Ï «ﬁœ— «„‘ÌÂ« ÂÏ ŒÿÊÂ Ê«ÕœÂ »” «›ﬁÏ «Ê —«”Ï
	int dx = abs(tx - fx);
    int dy = abs(ty - fy);
    //⁄·‘«‰ « «ﬂœ «‰Â „ Õ—ﬂ‘ »‘ﬂ· ﬁÿ—Ï
	if( (dx == 1 && dy == 0) || (dx == 0 && dy == 1)){
		board[tx][ty] = sym;
        board[fx][fy] = Blank;
		++n_moves;
        return true;
	}
	else{
		return false;
	}
	
}

//****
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

    //»›Õ’ «·’›Ê› Ê«·«⁄ﬂœÂ
	for (int i = 0; i < 4; ++i) {
    	for(int j = 0 ; j <= 1 ; ++j){
    		if ((board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s)) {
                return true;
            }
            if ((board[j][i] == s && board[j+1][i] == s && board[j+2][i] == s)) {
                return true;
            }
        }
        
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }
    
    //›Õ’ «·«ﬁÿ«— \ 
    for(int i = 0 ; i <=1 ; ++i){
    	for(int j = 0 ; j <=1 ; ++j){
    		if(board[i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s){
    			return true;
			}
		}
	}
	
	//›Õ’ «·«ﬁÿ«— /
    for(int i = 0 ; i <=1 ; ++i){
    	for(int j = 2 ; j <=3 ; ++j){
    		if(board[i][j] == s && board[i+1][j-1] == s && board[i+2][j-2] == s){
    			return true;
			}
		}
	}
	
	return false;

}

bool TicTac4Board::is_draw(const bgf::Player<char>& player) const {
	// Ê ﬂ”» Œ·«’ „›Ì‘  ⁄«œ·
	if(is_win(player)){
		return false;
	}
	
	//⁄·‘«‰ „ œŒ·‘ ›Ï ·Ê» ·Ê „›Ì‘ Õœ ⁄«Ê“ Ìﬂ”»
	int max_move = 50 ;
	if(n_moves >= max_move){
		return true;
	}
	
}


//******for AI   »—Ã⁄ ‰”ŒÂ „‰ «·»Ê—œ ⁄·‘«‰ «Ã—» ⁄·ÌÂ« 
std::unique_ptr<bgf::Board<char>> TicTac4Board::clone() const {
    return std::make_unique<TicTac4Board>(*this);
}

//******for ai and random
std::vector<bgf::Move<char>> TicTac4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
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


//-------***minimax ***--------
class TicTac4AIPlayer : public bgf::Player<char> {
private:
    int max_depth;

    char opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    int evaluate(const bgf::Board<char>& b, int depth) const {
        bgf::Player<char> ai_p("AI", symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp_p("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);

        if (b.is_win(ai_p))  return 100 - depth;
        if (b.is_win(opp_p)) return -100 + depth;
        return 0;
    }

    int minimax(bgf::Board<char>& b, int depth, bool is_max) const {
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

public:
    TicTac4AIPlayer(std::string name, char symbol, int depth = 4)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

    std::optional<bgf::Move<char>> choose_move() override {
        const bgf::Board<char>* const_b = get_board_ptr();
        if (!const_b) return std::nullopt;

        //»⁄„· ‰”ŒÂ «Ã—» ⁄·ÌÂ«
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
};




//--------------tic tac ConsoleUI--------------

TicTac4ConsoleUI::TicTac4ConsoleUI() : bgf::ConsoleUI<char>(4){
	
}

//to know name and type of players and create them in arr 
array<shared_ptr<bgf::Player<char> , 2>> TicTac4ConsoleUI::setup_players(){
	auto create_player = [this](string& label, char symbol) -> shared_ptr<Player<char>>{
	    
	    string name = prompt_player_name(label); // œ«·Â „”«⁄œÂ „ÊÃÊœÂ ›Ï «·ﬂÊ‰”Ê· ÌÊ «Ï
        bgf::PlayerType type = prompt_player_type(label);

	    switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol);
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

//take move from human and return this move (optional beacuase any failure move return nullopt)
optional<bgf::Move<char>> XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy , tx , ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from x and from y and to x and to y (0 to 3): ";

    while (!(std::cin >> fx >> fy >> tx >> ty) || fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
	tx < 0 || tx > 3 || ty < 0 || ty > 3) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol() , fx , fy);
}




