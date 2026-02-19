#pragma once
#include "MineSweeper.h"

class GameManager {
	GameState gameState;
	MineSweeper mineSweeper;
	bool enableAnimation;

	void PrintGameState();
	void ExecuteSuccess(string input);
	void ExecuteFail(string input);
public:
	GameManager();
	bool Execute(string input);		// Return 1 if the program is termating, 0 otherwise
	void setEnableAnimation(bool enable);
};