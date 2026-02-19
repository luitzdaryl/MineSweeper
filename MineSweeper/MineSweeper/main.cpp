// Name: B10815019-> Luitz Daryl Evens PH
// Name: B10815021-> Tommy Ziah Joseph
// Name: Chen Shu An
// Date: April 15, 2023
// Last Update: April 26, 2023
// Problem statement: MineSweeper Game

#include "GameManager.h"
#include <time.h>
using namespace std;

int main(int argc, char* argv[]) {
	srand(time(NULL));

	// Start the main game loop
	GameManager gameManager;
	string input;
	int inputMode = 0; // 0 -> Command Input, 1 = GUI, 2 = File Input
	
	// Handling the input arguments
	if (argc > 1) {
		string CommandMode = argv[1];
		if (CommandMode == "CommandFile") {
			if (argc < 4) {
				cout << "[Error] Please entails the <Input filename> and <Output filename> !!" << endl;
				return 0;
			}
			string inputFilename = argv[2];
			string outputFilename = argv[3];
			ifstream fin(inputFilename);
			ofstream fout(outputFilename);
			if (!fin) {
				cout << "[Error] Unable to open the input file <" << inputFilename << "> !!" << endl;
				fin.close();
				fout.close();
				return 0;
			}
			if (!fout) {
				cout << "[Error] Unable to open the output file <" << outputFilename << "> !!" << endl;
				fin.close();
				fout.close();
				return 0;
			}
			cout.rdbuf(fout.rdbuf());
			// Start the game loop
			while (getline(fin, input)) {
				if (gameManager.Execute(input)) {
					fin.close();
					fout.close();
					return 0;
				}
			}
			fin.close();
			fout.close();
			return 0;
		}
		else if (CommandMode == "CommandInput") {
			inputMode = 0;
		}
		else if (CommandMode == "GUI") {
			inputMode = 1;
		}
		else {		// Unkown command mode
			cout << "[Error] Unknown command mode!!" << endl;
			return 0;
		}
	}

	// Play background music
	bool isPlaying = PlaySound(TEXT("Sounds/BGM.wav"), NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);

	// The game loop for manual input (either command line or GUI)
	if (inputMode == 0) {		//	Command line input
		gameManager.setEnableAnimation(true);	// Turn on the animation
		while (getline(cin, input)) {
			if (gameManager.Execute(input)) return 0;
		}
	}
	else {		// GUI	(Not implemented)
		cout << "This interface is not implemented!!" << endl;
		cout << "Please try other Input Format!!" << endl;
	}
}