/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

class Game2048 {
public:
	Game2048() {
		board = vector<vector<int>>(4, vector<int>(4, 0));
		score = 0;
		bestScore = 0;
		addRandomTile();
		addRandomTile();
	}


	void play() {
		char move;
		while (true) {
			printBoard();

			if (isGameOver()) {
				cout << endl << "Game Over! No more moves." << endl;
				cout << "Press R to reset or Q to quit: ";
				cin >> move;
				move = tolower(move);
				if (move == 'r') reset();
				else break;
				continue;
				// game over function
			}

			cout << "Move (W/A/S/D), R = Reset, Q = Quit: ";
			cin >> move;
			move = tolower(move);

			if (move == 'r') {
				reset();
				continue;
			}
			if (move == 'q') break;

			bool changed = false;
			switch (move) {
			case 'w':
				changed = moveUp();
				break;
			case 's':
				changed = moveDown();
				break;
			case 'a':
				changed = moveLeft();
				break;
			case 'd':
				changed = moveRight();
				break;
			default:
				cout << "Invalid input!" << endl;;
				continue;
			}
			// movement calling the nessecary functions

			if (changed)
				addRandomTile();
		}
	}

private:
	vector<vector<int>> board;
	int score;
	int bestScore;

	// Random tile
	void addRandomTile() {
		vector<pair<int,int>> empty;
		// Int pairs for rows and columns and empty for the rest 0s

		for (int r = 0; r < 4; r++)
			for (int c = 0; c < 4; c++)
				if (board[r][c] == 0)
					empty.emplace_back(r, c);
		// adds element straight to vector unlike push_back which is temp

		if (empty.empty()) return;

		int idx = rand() % empty.size();
		auto [r, c] = empty[idx];

		int prob = rand() % 10;
		if (prob < 9)
			board[r][c] = 2;
		else
			board[r][c] = 4;

		// adding random number to board
	}

	// Print board
	void clearScreen() {
		cout << "\033[2J\033[H";
		// ansi escape code
	}

	void printBoard() {
		clearScreen();
		cout << endl << "2048 Game" << endl;
		cout << "Score: " << score << "   Best: " << bestScore << endl << endl;

		for (const auto &row : board) {
			for (int cell : row) {
				cout << setw(5) << (cell == 0 ? "." : to_string(cell));
				// sets the wdith, if true or false will print int to string
			}
			cout << endl;
		}
		cout << endl;
	}

	// Move logic
	bool moveLeft() {
		bool changed = false;

		for (int r = 0; r < 4; r++) {
			vector<int> row = board[r];
			vector<int> comp;

			for (int x : row)
				// range based for loop, goes through each element
				if (x != 0)
					comp.push_back(x);
			// temp vector to store non 0 values

			for (int i = 0; i + 1 < comp.size(); i++) {
				if (comp[i] == comp[i + 1]) {
					comp[i] *= 2;
					score += comp[i];          // add merged value to score
					if (score > bestScore)     // update best score
						bestScore = score;
					comp.erase(comp.begin() + i + 1);
					i++; // skip next to prevent double merge
				}
			}

			comp.resize(4, 0);
			// keeps the board 4x4 after merging

			if (comp != board[r]) {
				board[r] = comp;
				changed = true;
			}
		}

		return changed;
		// if the board actually changed
	}

	bool moveRight() {
		for (auto &row : board) reverse(row.begin(), row.end());
		bool changed = moveLeft();
		for (auto &row : board) reverse(row.begin(), row.end());
		return changed;
		// goes through each row then reverses it, then calls the move left function
	}

	bool moveUp() {
		transpose();
		bool changed = moveLeft();
		transpose();
		return changed;
		// swaps the coloumns and rows, then calls move left function then swaps back
	}

	bool moveDown() {
		transpose();
		bool changed = moveRight();
		transpose();
		return changed;
	}

	void transpose() {
		for (int r = 0; r < 4; r++)
			for (int c = r + 1; c < 4; c++)
				swap(board[r][c], board[c][r]);
	}

	// Game over check
	bool isGameOver() {
		// Empty cell exists
		for (auto &row : board)
			for (int x : row)
				if (x == 0)
					return false;

		// Merge available
		for (int r = 0; r < 4; r++)
			for (int c = 0; c < 4; c++) {
				if (r + 1 < 4 && board[r][c] == board[r + 1][c]) return false;
				if (c + 1 < 4 && board[r][c] == board[r][c + 1]) return false;
			}
		// checking if move is available

		return true;
	}

	// reset board
	void reset() {
		for (auto &row : board)
			for (int &cell : row) cell = 0;
		score = 0;  // reset current score
		addRandomTile();
		addRandomTile();
	}
};

int main() {
	srand(time(nullptr));  // random seed

	Game2048 game;
	game.play();
	// starts the game using play function
	return 0;
}


