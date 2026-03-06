#include "BingoCard.h"


BingoCard::BingoCard(int size) {
	board_size = size;

	board = new vector<vector<int>*>();
	marked = new vector<vector<bool>*>();

	for (int row {0}; row < size; row++){
		board->push_back(new vector<int>(size, 0));
		marked->push_back(new vector<bool>(size, false));
	}

	fill();
}

// HINT: using a stringstream object makes the formatting a bit easier
string BingoCard::toString() {
	string res {""};

	for (int r {0}; r < board_size; r++){
		for (int c {0}; c < board_size; c++){
			bool isMarked {this->marked->at(r)->at(c)};
			int num {this->board->at(r)->at(c)};
			
			if (isMarked){
				res += "(" + to_string(num) + ") ";
			}
			else{
				res += to_string(num) + " ";
			}
		}

		res += "\n";
	}

	return res;
}

void BingoCard::call(int num) {
	for (int r {0}; r < board_size; r++){
		for (int c {0}; c < board_size; c++){
			int currNum {this->board->at(r)->at(c)};

			if (currNum == num) this->marked->at(r)->at(c) = true;
		}
	}
}

void BingoCard::clearBoard() {
	for (int r {0}; r < board_size; r++){
		for (int c {0}; c < board_size; c++){
			this->marked->at(r)->at(c) = false;
		}
	}
}

/* HINT: Use fill as a template for looping through the board
*		 You may also change out badRand for randomfunc if you
*		 want to test code with actually randomly generated boards
*/
void BingoCard::fill() {
	vector<int> range{ 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
	for (int col = 0; col < board_size; col++) {
		random_shuffle(range.begin(), range.end(), badRand);
		
		// random_shuffle depreceated c++14, removed c++17
		// using std::shuffle() instead which requires a RNG URBG function
		// this is because the call uses a RNG 
		//std::mt19937 rng(std::random_device{}());
		//shuffle(range.begin(), range.end(), rng);

		for (int row = 0; row < board_size; row++) {
			board->at(row)->at(col) = range.at(row) + (15 * col);
			marked->at(row)->at(col) = false;
		}
	}
}

bool BingoCard::checkVertical() {
	// move across top row
	// if one col in the top row is true, we check the rest of the col, iterating downward
	// if even just one in that col we are iterating over is false, we break the inner loop
	// at the end of the function, we should have a return false for the control path where the loop didn't find any 

	for (int c {0}; c < board_size; c++){
		if (!marked->at(0)->at(c)) continue;  // top row is false
		else{  // top row is true, might indicate a col full of true
			for (int r {1}; r < board_size; r++){  // we know first index is true, so we can skip it
				if (!marked->at(r)->at(c)) break;  // any time we encounter a false, the whole col is bad
				if (r == board_size - 1) return true;				
			}
		}
	}

	return false;
}

bool BingoCard::checkHorizontal() {
	// move across left col
	// if one row in the top row is true, we check the rest of the row, iterating right
	// if even just one in that row we are iterating over is false, we break the inner loop
	// at the end of the function, we should have a return false for the control path where the loop didn't find any 

	for (int r {0}; r < board_size; r++){
		if (!marked->at(r)->at(0)) continue;  // left col is false
		else{  // left col is true, might indicate a row full of true
			for (int c {1}; c < board_size; c++){
				if (!marked->at(r)->at(c)) break;
				if (c == board_size - 1) return true;
			}
		}
	}

	return false;
}

bool BingoCard::checkDiagonal() {
	// for each of the following two cases, we check corners before looping for a small optimization
	// if either corner is false, we can skip the loops for that diagonal

	// check top left -> bottom right by checking corners, if both corners are true, iterate incrementally by one
	// then check top right -> bottom left, if both corners are true, iterate 

	// checking top left -> bottom right
	if (marked->at(0)->at(0) && marked->at(board_size - 1)->at(board_size - 1)){  // checking corners
		for (int i {0}; i < board_size; i++){
			if (!marked->at(i)->at(i)) break;
			if (i == board_size - 1) return true;
		}
	}

	bool valid {true};  // used to break out of outer loop if invalid found

	// checking top right -> bottom left
	if (marked->at(0)->at(board_size - 1) && marked->at(board_size - 1)->at(0)){  // checking corners
		for (int r {0}; r < board_size; r++){
			for (int c {board_size - 1}; c >= 0; c--){
				if (!marked->at(r)->at(c)) break;
				if (c == board_size - 1) return true;
			}
		}
	}

	return false;
}

bool BingoCard::checkBingo() {
	return (checkVertical() || checkHorizontal() || checkDiagonal());
}

//Do not touch these two functions.
int randomfunc(int j) {
	return rand() % j;
}

int badRand(int j) {
	return 100 % j;
}
