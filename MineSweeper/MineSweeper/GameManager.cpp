#include "GameManager.h"

GameManager::GameManager() {
	enableAnimation = false;
	gameState = StandBy;
}

void GameManager::setEnableAnimation(bool enable) {
	enableAnimation = enable;
	mineSweeper.setEnableAnimation(enable);
}

void GameManager::ExecuteSuccess(string input) {
	cout << "<" << input << "> : Success" << endl;
}

void GameManager::ExecuteFail(string input) {
	cout << "<" << input << "> : Failed" << endl;
}

bool GameManager::Execute(string input) {
	stringstream ss(input);
	string command;
	ss >> command;
	if (command == "Load") {
		if(gameState != StandBy) {		// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		string loadTar;
		ss >> loadTar;
		if (loadTar == "BoardFile") {
			string filename;
			ss >> filename;
			if (!mineSweeper.LoadBoardFile(filename)) ExecuteFail(input);
			else ExecuteSuccess(input);
		}
		else if (loadTar == "RandomCount") {
			int m, n, bombNum;
			ss >> m >> n >> bombNum;
			if (!mineSweeper.LoadBoardWithRandomCount(m, n, bombNum)) ExecuteFail(input);
			else ExecuteSuccess(input);
		}
		else if (loadTar == "RandomRate") {
			int m, n;
			float rate;
			ss >> m >> n >> rate;
			if (!mineSweeper.LoadBoardWithRandomRate(m, n, rate)) ExecuteFail(input);
			else ExecuteSuccess(input);
		}
		else {	// Unkown printing target
			ExecuteFail(input);
		}
	}
	else if (command == "StartGame") {		
		if (gameState != StandBy) {			// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		if (!mineSweeper.isBoardLoaded()) {	// Check if the board is loaded
			ExecuteFail(input);
			return 0;
		}
		gameState = Playing;
		ExecuteSuccess(input);
	}
	else if (command == "Print") {			// It is considered valid in all 3 states
		string printTar;
		ss >> printTar;
		if (printTar == "GameBoard") {
			cout << "<" << input << "> : " << endl;
			mineSweeper.PrintGameBoard();
		}
		else if (printTar == "GameState") {
			cout << "<" << input << "> : ";
			PrintGameState();
		}
		else if (printTar == "GameAnswer") {
			cout << "<" << input << "> : " << endl;
			mineSweeper.PrintGameAnswer();
		}
		else if (printTar == "BombCount") {
			int count = mineSweeper.GetBombCount();
			if(count == -1) ExecuteFail(input);
			else cout << "<" << input << "> : " << count << endl;
		}
		else if (printTar == "FlagCount") {
			int count = mineSweeper.GetFlagCount();
			if (count == -1) ExecuteFail(input);
			else cout << "<" << input << "> : " << count << endl;
		}
		else if (printTar == "OpenBlankCount") {
			int count = mineSweeper.GetOpenBlankCount();
			if (count == -1) ExecuteFail(input);
			else cout << "<" << input << "> : " << count << endl;
		}
		else if (printTar == "RemainBlankCount") {
			int count = mineSweeper.GetRemainBlankCount();
			if (count == -1) ExecuteFail(input);
			else cout << "<" << input << "> : " << count << endl;
		}
		else {	// Unkown printing target
			ExecuteFail(input);
		}
	}
	else if (command == "LeftClick") {		
		if (gameState != Playing) {			// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		int x, y;
		ss >> x >> y;
		int clickResult = mineSweeper.LeftClick(x, y);
		if (clickResult) ExecuteSuccess(input);
		else ExecuteFail(input);
		// Check if game is over
		if (clickResult == 2) {
			if (enableAnimation) {
				for (int i = 30; i >= 1; --i) {
					system("cls");
					for (int j = 0; j < i; ++j) cout << " ";
					cout << "You won!! :)" << endl;
					Sleep(30);
				}
				system("cls");
			}
			cout << "You won!! :)" << endl;
			gameState = GameOver;
		}
		else if (clickResult == 3) {
			if (enableAnimation) {
				for (int i = 30; i >= 1; --i) {
					system("cls");
					for (int j = 0; j < i; ++j) cout << " ";
					cout << "GameOver, you lose :(" << endl;
					Sleep(30);
				}
				system("cls");
			}
			cout << "GameOver, you lose :(" << endl;
			gameState = GameOver;
		}
	}
	else if (command == "RightClick") {		
		if (gameState != Playing) {			// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		int x, y;
		ss >> x >> y;
		if (mineSweeper.RightClick(x, y)) ExecuteSuccess(input);
		else ExecuteFail(input);
	}
	else if (command == "Replay") {
		if (gameState != GameOver) {		// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		// Reset the boardState in MineSweeper
		mineSweeper.resetBoardState();
		ExecuteSuccess(input);
		gameState = StandBy;
	}
	else if (command == "Quit") {
		if (gameState != GameOver) {		// Check if the command is valid in current state
			ExecuteFail(input);
			return 0;
		}
		ExecuteSuccess(input);
		return 1;
	}
	else {	// Unkown command
		ExecuteFail(input);
		return 0;
	}
	return 0;
}

void GameManager::PrintGameState() {
	if (gameState == GameState::StandBy) {
		cout << "Standby" << endl;
	}
	else if (gameState == GameState::Playing) {
		cout << "Playing" << endl;
	}
	else if (gameState == GameState::GameOver) {
		cout << "GameOver" << endl;
	}
}
