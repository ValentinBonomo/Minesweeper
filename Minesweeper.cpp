#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cmath>
#include <Windows.h>
#include <algorithm>

using namespace std;

class Minesweeper {
public:
	Minesweeper();
	void initGame();
	void displayGrid(int nbr);
	bool isGameOver = false;
	int width, height, mines;
	void generateMines();
	int firstX;
	int firstY;
	int x, y;
	void askFirstCell();
	vector<vector<char>> grid;
	vector<vector<char>> gridPlayer;
	void nextMove();
	void revealCell(int row, int col);
	int cellsLeft;
	bool useAlphabet;
	bool isDifficultySelected = false;
	int letterToNumber(char letter);
	char numberToLetter(int num);
	void displayGridWithLabels(int nbr);

private:
	unsigned int seed;
};

Minesweeper::Minesweeper()
{
	width = 0;
	height = 0;
	mines = 0;
	useAlphabet = true;
}

void Minesweeper::initGame() {
	seed = time(nullptr);
	cout << "Select Minesweeper Difficulty:\n";
	cout << "1. Easy (9x9 grid with 10 mines)\n";
	cout << "2. Medium (16x16 grid with 40 mines)\n";
	cout << "3. Hard (16x30 grid with 99 mines)\nEnter a Number : ";
	int difficulty;

	if (cin >> difficulty) {
		cin.ignore(10000, '\n');
		switch (difficulty)
		{
		case 1:
			cout << "You selected Easy difficulty.\n";
			width = 9;
			height = 9;
			mines = 10;
			useAlphabet = true;
			isDifficultySelected = true;
			break;
		case 2:
			cout << "You selected Medium difficulty.\n";
			width = 16;
			height = 16;
			mines = 40;
			useAlphabet = true;
			isDifficultySelected = true;
			break;
		case 3:
			cout << "You selected Hard difficulty.\n";
			width = 30;
			height = 16;
			mines = 99;
			useAlphabet = false;
			isDifficultySelected = true;
			break;
		default:
			cout << "Invalid selection. Please choose 1, 2, or 3.\n\n";
			Sleep(1000);
			isDifficultySelected = false;
			return;
		}
	}
	else {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Invalid input! Enter a number.\n\n";
		Sleep(1500);
		isDifficultySelected = false;
		return;
	}

	grid = vector<vector<char>>(height, vector<char>(width, '0'));
	gridPlayer = vector<vector<char>>(height, vector<char>(width, '0'));
	cellsLeft = width * height - mines;
	system("cls");
	askFirstCell();
	generateMines();
	revealCell(firstY, firstX);
	displayGridWithLabels(1);
}

void Minesweeper::generateMines()
{
	unsigned int R = seed;
	auto rPos = [&R]() {
		R = (214013 * R + 2531011);
		return (R >> 16) & 0x7FFF;
		};
	int actualNbrOfMine = 0;

	while (actualNbrOfMine < mines) {
		int testPosX = rPos() % width;
		int testPosY = rPos() % height;

		if (abs(testPosX - firstX) > 1 || abs(testPosY - firstY) > 1)
		{
			if (grid[testPosY][testPosX] != '#')
			{
				grid[testPosY][testPosX] = '#';
				actualNbrOfMine++;
			}
		}
	}

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (grid[i][j] == '#') continue;
			int mineCount = 0;
			for (int di = -1; di <= 1; di++) {
				for (int dj = -1; dj <= 1; dj++) {
					if (di == 0 && dj == 0) continue;
					int ni = i + di;
					int nj = j + dj;
					if (ni >= 0 && ni < height && nj >= 0 && nj < width) {
						if (grid[ni][nj] == '#') {
							mineCount++;
						}
					}
				}
			}
			if (mineCount > 0) grid[i][j] = mineCount + '0';
		}
	}
}

int Minesweeper::letterToNumber(char letter) {
	letter = toupper(letter);
	if (letter >= 'A' && letter <= 'Z') {
		return letter - 'A';
	}
	return -1;
}

char Minesweeper::numberToLetter(int num) {
	if (num >= 0 && num < 26) {
		return 'A' + num;
	}
	return '?';
}

void Minesweeper::displayGridWithLabels(int nbr) {
	system("cls");

	vector<vector<char>>* displayedGrid;
	if (nbr == 1) {
		displayedGrid = &gridPlayer;
		cout << "Cells remaining: " << cellsLeft << "\n\n";
	}
	else {
		displayedGrid = &grid;
		cout << "Full grid (all mines revealed)\n\n";
	}

	if (useAlphabet) {
		cout << "     ";
		for (int j = 0; j < width; j++) {
			cout << " " << numberToLetter(j);
		}
		cout << "\n";
	}
	else {
		cout << "     ";
		for (int j = 1; j <= width; j++) {
			if (j < 10) {
				cout << "  " << j;
			}
			else {
				cout << " " << j;
			}
		}
		cout << "\n";
	}

	cout << "    +";
	if (useAlphabet) {
		for (int j = 0; j < width; j++) {
			cout << "--";
		}
	}
	else {
		for (int j = 0; j < width; j++) {
			cout << "---";
		}
	}
	cout << "\n";

	for (int i = 0; i < height; i++) {
		if (i + 1 < 10) {
			cout << "  " << (i + 1) << " |";
		}
		else {
			cout << " " << (i + 1) << " |";
		}

		for (int j = 0; j < width; j++) {
			if (useAlphabet) {
				cout << " " << (*displayedGrid)[i][j];
			}
			else {
				cout << "  " << (*displayedGrid)[i][j];
			}
		}
		cout << "\n";
	}
	cout << "\n";
}

void Minesweeper::askFirstCell()
{
	system("cls");
	cout << "Grid: " << width << "x" << height << " with " << mines << " mines\n\n";

	displayGridWithLabels(1);

	if (useAlphabet) {
		string colLetter;
		bool validInput = false;
		while (!validInput) {
			cout << "Enter column (A-" << numberToLetter(width - 1) << "): ";
			cin >> colLetter;
			cin.ignore(10000, '\n');
			if (colLetter.size() == 1) {
				firstX = letterToNumber(colLetter[0]);
				if (firstX >= 0 && firstX < width) {
					validInput = true;
				}
				else {
					cout << "Invalid column! Try again.\n";
				}
			}
			else {
				cout << "Invalid input! Enter a single letter.\n";
			}
		}

		validInput = false;
		while (!validInput) {
			cout << "Enter row (1-" << height << "): ";
			if (cin >> firstY) {
				cin.ignore(10000, '\n');
				if (firstY >= 1 && firstY <= height) {
					firstY--;
					validInput = true;
				}
				else {
					cout << "Invalid row! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input! Enter a number.\n";
			}
		}
	}
	else {
		bool validInput = false;
		while (!validInput) {
			cout << "Enter column (1-" << width << "): ";
			if (cin >> firstX) {
				cin.ignore(10000, '\n');
				if (firstX >= 1 && firstX <= width) {
					firstX--;
					validInput = true;
				}
				else {
					cout << "Invalid column! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input! Enter a number.\n";
			}
		}

		validInput = false;
		while (!validInput) {
			cout << "Enter row (1-" << height << "): ";
			if (cin >> firstY) {
				cin.ignore(10000, '\n');
				if (firstY >= 1 && firstY <= height) {
					firstY--;
					validInput = true;
				}
				else {
					cout << "Invalid row! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Invalid input! Enter a number.\n";
			}
		}
	}
}

void Minesweeper::displayGrid(int nbr)
{
	displayGridWithLabels(nbr);
}

void Minesweeper::nextMove()
{
	if (useAlphabet) {
		string colLetter;
		bool validInput = false;
		while (!validInput) {
			cout << "Enter column (A-" << numberToLetter(width - 1) << "): ";
			cin >> colLetter;
			cin.ignore(10000, '\n');
			if (colLetter.size() == 1) {
				x = letterToNumber(colLetter[0]);
				if (x >= 0 && x < width) {
					validInput = true;
				}
				else {
					displayGridWithLabels(1);
					cout << "Invalid column! Try again.\n";
				}
			}
			else {
				displayGridWithLabels(1);
				cout << "Invalid input! Enter a single letter.\n";
			}
		}

		validInput = false;
		while (!validInput) {
			cout << "Enter row (1-" << height << "): ";
			if (cin >> y) {
				cin.ignore(10000, '\n');
				if (y >= 1 && y <= height) {
					y--;
					validInput = true;
				}
				else {
					displayGridWithLabels(1);
					cout << "Invalid row! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				displayGridWithLabels(1);
				cout << "Invalid input! Enter a number.\n";
			}
		}
	}
	else {
		bool validInput = false;
		while (!validInput) {
			cout << "Enter column (1-" << width << "): ";
			if (cin >> x) {
				cin.ignore(10000, '\n');
				if (x >= 1 && x <= width) {
					x--;
					validInput = true;
				}
				else {
					displayGridWithLabels(1);
					cout << "Invalid column! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				displayGridWithLabels(1);
				cout << "Invalid input! Enter a number.\n";
			}
		}

		validInput = false;
		while (!validInput) {
			cout << "Enter row (1-" << height << "): ";
			if (cin >> y) {
				cin.ignore(10000, '\n');
				if (y >= 1 && y <= height) {
					y--;
					validInput = true;
				}
				else {
					displayGridWithLabels(1);
					cout << "Invalid row! Try again.\n";
				}
			}
			else {
				cin.clear();
				cin.ignore(10000, '\n');
				displayGridWithLabels(1);
				cout << "Invalid input! Enter a number.\n";
			}
		}
	}

	revealCell(y, x);

	if (!isGameOver) {
		displayGridWithLabels(1);
	}

	if (cellsLeft == 0 && !isGameOver) {
		isGameOver = true;
		cout << "\n";
		cout << "  *******************************\n";
		cout << "  *  CONGRATULATIONS! You won!  *\n";
		cout << "  *******************************\n\n";
		system("pause");
		cout << "\nHere's the full grid:\n\n";
		displayGridWithLabels(2);
	}
}

void Minesweeper::revealCell(int row, int col)
{
	if (row < 0 || row >= height || col < 0 || col >= width) {
		return;
	}

	if (gridPlayer[row][col] != '0') {
		return;
	}

	if (grid[row][col] == '#') {
		isGameOver = true;
		gridPlayer[row][col] = '#';
		displayGridWithLabels(1);
		cout << "\n";
		cout << "  **********************\n";
		cout << "  *  BOOM! Game Over!  *\n";
		cout << "  **********************\n\n";
		cout << "Press any key to see where all the mines were!\n\n";
		system("pause");
		displayGridWithLabels(2);
		return;
	}

	if (grid[row][col] == '0') {
		gridPlayer[row][col] = '.';
		cellsLeft--;

		for (int di = -1; di <= 1; di++) {
			for (int dj = -1; dj <= 1; dj++) {
				if (di == 0 && dj == 0) continue;
				int ni = row + di;
				int nj = col + dj;
				revealCell(ni, nj);
			}
		}
	}
	else {
		gridPlayer[row][col] = grid[row][col];
		cellsLeft--;
	}
}

int main()
{
	Minesweeper game;

	while (!game.isDifficultySelected) {
		system("cls");
		game.initGame();
	}

	if (!game.isGameOver) {
		while (!game.isGameOver) {
			game.nextMove();
		}
	}

	cout << "\nThanks for playing!\n";
	system("pause");
	return 0;
}