#include "MineSweeper.h"

// Helper function
void gotoxy(short x, short y)
{
	HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD position = { x, y };

	SetConsoleCursorPosition(hStdout, position);
}

MineSweeper::MineSweeper() {
	width = height = 0;
	board = boardState = NULL;
}

bool MineSweeper::InitBoard(int M, int N) {
	// Remove the original board if it exists
	if (board) {
		for (int i = 0; i < width; ++i) delete[] board[i];
		delete[] board;
	}
	if (boardState) {
		for (int i = 0; i < width; ++i) delete[] boardState[i];
		delete[] boardState;
	}
	// Setting the board size
	height = M;
	width = N;
	// Initialize the board
	board = new int* [width];
	boardState = new int* [width];	// 0 -> closed, 1 -> flagged, 2 -> questionMark, -1 -> unlocked
	for (int i = 0; i < width; ++i) {
		board[i] = new int[height];
		boardState[i] = new int[height] {0};
	}
	return true;
}

bool MineSweeper::UpdateBoard() {
	if (!board) return false;
	// Clear up the board
	for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) if (board[x][y] != -1) board[x][y] = 0;
	// Extending the board
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if (board[x][y] == -1) {
				for (int dx = -1; dx <= 1; ++dx) {
					for (int dy = -1; dy <= 1; ++dy) {
						if (x + dx >= 0 && x + dx < width && y + dy >= 0 && y + dy < height && board[x + dx][y + dy] != -1) {	// In the valid range
							board[x + dx][y + dy]++;
						}
					}
				}
			}
		}
	}
	return true;
}

bool MineSweeper::LoadBoardFile(string filename) {
	// Loading the board
	ifstream fin(filename);
	if (!fin) return false;
	int M, N;
	fin >> M >> N;
	if (M < 0 || N < 0) return false;
	if(!InitBoard(M, N)) return false;	// Initialize the board
	// Reading the board content from the given file
	string inputRow;
	for (int y = 0; y < height; ++y) {
		if (!(fin >> inputRow || inputRow.size() != width)) return false;
		for (int x = 0; x < width; ++x) {
			if (inputRow[x] == 'O') board[x][y] = 0;
			else if (inputRow[x] == 'X') board[x][y] = -1;
			else return false;
		}
	}
	if (!UpdateBoard()) return false;
	return true;
}

bool MineSweeper::LoadBoardWithRandomCount(int M, int N, int bombNum) {
	// Validity check
	if (M < 0 || N < 0 || bombNum < 0 || bombNum > M * N) {	// Unable to create the board with the number of bombs greater than map size or with negative size
		return false;
	}
	// Init the board
	if (!InitBoard(M, N)) return false;
	// Randomly generating the board
	for (int i = 0; i < bombNum; ++i) {
		board[i % width][i / width] = -1;
	}
	// Shuffling
	int MN = M * N;
	for (int i = 0; i < MN; ++i) {
		int idx = (rand() * rand()) % MN;
		swap(board[i % width][i / width], board[idx % width][idx / width]);
	}
	if (!UpdateBoard()) return false;
	return true;
}

bool MineSweeper::LoadBoardWithRandomRate(int M, int N, float rate) {
	int bombNum = (int)((float)M * (float)N * rate);
	// Validity check
	if (M < 0 || N < 0 || bombNum < 0 || bombNum > M * N) {	// Unable to create the board with the number of bombs greater than map size or with negative size
		return false;
	}
	return LoadBoardWithRandomCount(M, N, bombNum);
}

bool MineSweeper::PrintGameBoard() {
	if (!board) return false;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if (boardState[x][y] == 0) cout << "# ";
			else if (boardState[x][y] == 1) cout << "f ";
			else if (boardState[x][y] == 2) cout << "? ";
			else cout << board[x][y] << " ";
		}
		cout << endl;
	}
	return true;
}

bool MineSweeper::PrintGameAnswer() {
	if (!board) return false;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if (board[x][y] == -1) cout << "X ";	// Bomb
			else cout << board[x][y] << " ";		// Non-bomb
		}
		cout << endl;
	}
	return true;
}

int MineSweeper::GetBombCount() {
	if (!board) return -1;
	int count = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			count += (board[x][y] == -1);
		}
	}
	return count;
}
int MineSweeper::GetFlagCount() {
	if (!board) return -1;
	int count = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			count += (boardState[x][y] == 1);
		}
	}
	return count;
}
int MineSweeper::GetOpenBlankCount() {
	if (!board) return -1;
	int count = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			count += (board[x][y] >= 0 && boardState[x][y] == -1);
		}
	}
	return count;
}
int MineSweeper::GetRemainBlankCount() {
	if (!board) return -1;
	int count = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			count += (board[x][y] >= 0 && boardState[x][y] != -1);
		}
	}
	return count;
}

int MineSweeper::LeftClick(int x, int y) {
	// Validity check
	if (x < 0 || y < 0 || x >= width || y >= height || (boardState[x][y] + 2) % 2) {
		return 0;
	}

	// Open the grid
	if (board[x][y] == -1) {	// Step on the bomb
		// Play explosion sound effect
		bool isPlaying = PlaySound(TEXT("Sounds/explosion.wav"), NULL, SND_FILENAME | SND_SYNC);
		PlaySound(TEXT("Sounds/BGM.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);
		// Play animation
		if (enableAnimation) {
			system("cls");
			PrintGameBoard();
			int left = 0, right = width - 1;
			int top = 0, bottom = height * 2 - 2;
			int N = (right + 1) * (bottom + 1);
			while (left <= right && top <= bottom) {
				for (int i = left; i <= right; i++) {
					gotoxy(top, i);
					cout << "O";
					Sleep(3000 / N);
				}
				top++;
				for (int i = top; i <= bottom; i++) {
					gotoxy(i, right);
					cout << "O";
					Sleep(3000 / N);
				}
				right--;

				// Check if elements are left in the last row
				if (top <= bottom) {
					for (int i = right; i >= left; i--) {
						gotoxy(bottom, i);
						cout << "O";
						Sleep(3000 / N);
					}
					bottom--;
				}

				// Check if elements are left in the last col
				if (left <= right) {
					for (int i = bottom; i >= top; i--) {
						gotoxy(i, left);
						cout << "O";
						Sleep(3000 / N);
					}
					left++;
				}
			}
		}
		return 3;	// Lose
	}
	else {	// Safe step
		// Play click sound effect
		bool isPlaying = PlaySound(TEXT("Sounds/click.wav"), NULL, SND_FILENAME | SND_SYNC);
		PlaySound(TEXT("Sounds/BGM.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);
		if (enableAnimation) {
			system("cls");
			PrintGameBoard();
			ExpandUnlockGrid(x, y);
			gotoxy(0, height);
		}
		else ExpandUnlockGrid(x, y);
		if (GetRemainBlankCount() == 0) return 2;	// Win
	}
	return 1;
}

bool MineSweeper::RightClick(int x, int y) {
	// Validity check
	if (x < 0 || y < 0 || x >= width || y >= height || boardState[x][y] == -1) {
		return false;
	}
	// Check the mark at grid(x, y)
	boardState[x][y] = (boardState[x][y] + 1) % 3;
	return true;
}

void MineSweeper::ExpandUnlockGrid(int x, int y) {	// Assume x and y are always valid
	if (board[x][y] == -1 || boardState[x][y] == -1  || boardState[x][y] == 1) return;
	boardState[x][y] = -1;
	if (enableAnimation) {	// Play expanding procedure
		gotoxy(x * 2, y);
		cout << board[x][y];
		Sleep(80);
	}
	if (board[x][y] == 0) {
		if (x - 1 >= 0) ExpandUnlockGrid(x - 1, y);
		if (x + 1 < width) ExpandUnlockGrid(x + 1, y);
		if (y - 1 >= 0) ExpandUnlockGrid(x, y - 1);
		if (y + 1 < height) ExpandUnlockGrid(x, y + 1);
	}
}

bool MineSweeper::isBoardLoaded() {
	return board != NULL;
}

bool MineSweeper::resetBoardState() {
	if (!board) return false;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			boardState[x][y] = 0;
		}
	}
}

void MineSweeper::setEnableAnimation(bool enable) {
	enableAnimation = enable;
}