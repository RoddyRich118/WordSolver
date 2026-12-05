#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <cctype>

using namespace std;

const int MAX_SIZE = 5;

char board[MAX_SIZE][MAX_SIZE];
bool visited[MAX_SIZE][MAX_SIZE];

int boardSize;

set<string> foundWords;
set<string> dictionary;

void loadDictionary(string filename)
{
	ifstream file(filename);
	string word;

	if (!file.is_open())
	{
		cout << " Beep Boop! Error opening dictionary file!\n";
		return;
	}

	while (getline(file, word))
	{
		for (char& c : word)
		{
			c = toupper(static_cast<unsigned char>(c));
		}

		word.erase(remove_if(word.begin(), word.end(),
			[](unsigned char c) { return isspace(c); }), word.end());

		if (!word.empty())
		{
			dictionary.insert(word);
		}
	}

	file.close();

	cout << "Dictionary loaded successfully!\n";
	cout << "Words loaded: " << dictionary.size() << "\n\n";
}

void searchWords(int row, int col, string currentWord)
{
	if (row < 0 || row >= boardSize ||
		col < 0 || col >= boardSize)
	{
		return;
	}

	if (visited[row][col])
	{
		return;
	}

	currentWord += board[row][col];

	visited[row][col] = true;

	if (currentWord.length() >= 3 &&
		dictionary.count(currentWord))
	{
		foundWords.insert(currentWord);
	}

	for (int r = -1; r <= 1; r++)
	{
		for (int c = -1; c <= 1; c++)
		{
			if (r != 0 || c != 0)
			{
				searchWords(row + r, col + c, currentWord);
			}
		}
	}

	visited[row][col] = false;
}

void displayWords()
{
	cout << "\n========== WORD HUNT RESULTS ==========\n";

	if (foundWords.empty())
	{
		cout << "No words found.\n";
		return;
	}

	cout << "Total words found: " << foundWords.size() << "\n\n";

	for (int length = 3; length <= boardSize * boardSize; length++)
	{
		bool headingDisplayed = false;

		for (const string& word : foundWords)
		{
			if (word.length() == length)
			{
				if (!headingDisplayed)
				{
					cout << "\n" << length << " LETTER WORDS:\n";
					headingDisplayed = true;
				}

				cout << word << "\n";
			}
		}
	}
}

int main()
{
	string filename = "wordlist.txt";

	cout << "==============================\n";
	cout << " WORD HUNT SOLVER\n";
	cout << "==============================\n\n";

	int choice;

	cout << "Choose your game size:\n";
	cout << "1. 4x4 Game\n";
	cout << "2. 5x5 Game\n";
	cout << "\nEnter choice: ";
	cin >> choice;

	if (choice == 1)
	{
		boardSize = 4;
	}
	else if (choice == 2)
	{
		boardSize = 5;
	}
	else
	{
		cout << "Invalid choice!\n";
		return 1;
	}

	loadDictionary(filename);

	if (dictionary.empty())
	{
		cout << "Dictionary is empty or could not be loaded.\n";
		return 1;
	}

	cout << "\nEnter the letters on your "
		<< boardSize << "x" << boardSize << " board.\n";

	cout << "Enter one row at a time, without spaces.\n\n";

	string rowInput;

	for (int i = 0; i < boardSize; i++)
	{
		cout << "Row " << i + 1 << ": ";
		cin >> rowInput;

		if (rowInput.length() != boardSize)
		{
			cout << "Incorrect number of letters!\n";
			return 1;
		}

		for (int j = 0; j < boardSize; j++)
		{
			board[i][j] =
				toupper(static_cast<unsigned char>(rowInput[j]));
		}
	}

	cout << "\nYour Game Board:\n\n";

	for (int i = 0; i < boardSize; i++)
	{
		for (int j = 0; j < boardSize; j++)
		{
			cout << board[i][j] << " ";
		}
		cout << "\n";
	}

	cout << "\nSearching for possible words...\n";

	for (int i = 0; i < boardSize; i++)
	{
		for (int j = 0; j < boardSize; j++)
		{
			searchWords(i, j, "");
		}
	}

	displayWords();

	cout << "\n=======================================\n";

	return 0;
}