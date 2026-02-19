#pragma once comment(lib, "winmm.lib")
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
// #include <conio.h>
// #include <consoleapi.h>
#include <windows.h>
using namespace std;

enum GameState {
	StandBy = 0,
	Playing,
	GameOver
}; 

class MineSweeper {
	int width, height;
	// board => -1 -> bomb, >=0 -> non-bomb (indicating the number of bombs nearby)
	// boardState => 0 -> closed, 1 -> flagged, 2 -> questionMark, -1 -> unlocked
	int** board, ** boardState;	// unlockBoard is used to store whether each grid is open
	bool enableAnimation;

	bool InitBoard(int M, int N);
	bool UpdateBoard();
	void ExpandUnlockGrid(int x, int y);
public:
	MineSweeper();
	bool LoadBoardFile(string filename);
	bool LoadBoardWithRandomCount(int M, int N, int bombNum);
	bool LoadBoardWithRandomRate(int M, int N, float rate);
	bool PrintGameBoard();
	bool PrintGameAnswer();
	int GetBombCount();
	int GetFlagCount();
	int GetOpenBlankCount();
	int GetRemainBlankCount();
	int LeftClick(int x, int y);		// 0 -> Failed, 1 -> Sucessful, 2 -> GameOver (Win), 3 -> GameOver (Lose)
	bool RightClick(int x, int y);
	bool isBoardLoaded();
	bool resetBoardState();
	void setEnableAnimation(bool enable);
};