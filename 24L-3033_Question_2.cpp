#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<time.h>
using namespace std;

// helper functions
int getLength(string s)
{
	int count = 0;
	while (s[count] != '\0')
	{
		count++;
	}
	return count;
}

int findChar(string s, char ch)
{
	for (int i = 0; i < getLength(s); i++)
	{
		if (s[i] == ch)
		{
			return i;
		}
	}
	return -1;  
}

char toUpperManual(char ch)
{
	if (ch >= 'a' && ch <= 'z')
	{
		return ch - 32;
	}
	return ch;
}


void printMessage(string message, bool printTop = true, bool printBottom = true)
{
	const int width = 33;

	if (printTop)
	{
		cout << " ";
		for (int i = 0;i < width + 2 ;i++)
		{
			cout << "-";
		}
		cout << "\n| ";
	}
	else
	{
		cout << "|";
	}

	bool front = true;
	for (int i = getLength(message); i < width;i++)
	{
		if (front)
		{
			message = " " + message;
		}
		else
		{
			message = message + " ";
		}
		front = !front;
	}
	cout << message << " | ";

	if (printBottom)
	{
		cout << "\n ";
		for (int i = 0;i < width+2;i++)
		{
			cout << "-";
		}
		cout << "\n";
	}
	else
	{
		if (message != "")
		{
			cout << "\n";
		}
	}
}

void drawHangman(int guessCount=0)
{
	if (guessCount >= 1)
	{
		printMessage("|",false,false);
	}
	else
	{
		printMessage("", false, false);
	}

	if (guessCount >= 2)
	{
		printMessage("|", false, false);
	}
	else
	{
		printMessage("", false, false);
	}

	if (guessCount >= 3)
	{
		printMessage("0", false, false);
	}
	else
	{
		printMessage("", false, false);
	}

	if (guessCount == 4)
	{
		printMessage("/ ", false, false);
	}

	if (guessCount == 5)
	{
		printMessage("/|  ", false, false);
	}

	if (guessCount >= 6)
	{
		printMessage("/|\\", false, false);
	}
	else
	{
		printMessage("", false, false);
	}

	if (guessCount >= 7)
	{
		printMessage("|", false, false);
	}
	else
	{
		printMessage("", false, false);
	}

	if (guessCount == 8)
	{
		printMessage("/", false, false);
	}

	if (guessCount >= 9)
	{
		printMessage("/ \\", false, false);
	}
	else
	{
		printMessage("", false, false);
	}

}

void printLetters(string input, char from, char to)
{
	string s = "";
	for (char i = from; i <= to;i++)
	{
		if (findChar(input,i) == -1)
		{
			s += i ;
			s += " ";
		}
		else
		{
			s += "  ";
		}
	}
	printMessage(s, false, false);
}

void printAvaliableLetters(string taken)
{
	printMessage("Avaliable Letters");
	printLetters(taken, 'A', 'M');
	printLetters(taken, 'N', 'Z');
}

bool printWordandcheckWin(string word, string guessed)
{
	bool won = true;
	string s;
	for (int i = 0;i < getLength(word);i++)
	{
		if (findChar(guessed,word[i]) == -1)
		{
			won = false;
			s += "_ ";
		}
		else
		{
			s += word[i];
			s += " ";
		}
	}
	printMessage(s, false);
	return won;
}

string loadWords(string path)
{
	ifstream reader(path);
	if (!reader.is_open())
	{
		cout << "File not found!";
		return ""; 
	}

	string temp;
	int lineCount = 0;
	while (getline(reader, temp))
	{
		lineCount++;
	}
	reader.close();

	if (lineCount == 0)
	{
		return "";
	}

	reader.open(path);
	string* words = new string[lineCount];

	for (int i = 0; i < lineCount; i++)
	{
		getline(reader, words[i]);
	}

	int randomIndex = rand() % lineCount;
	string randomWord = words[randomIndex];

	delete[] words;
	reader.close();

	for (int i = 0; i < getLength(randomWord); i++)
	{
		if (randomWord[i] >= 'a' && randomWord[i] <= 'z')
		{
			randomWord[i] -= 32;
		}
	}


	return randomWord;
}

int triesLeft(string word, string guessed)
{
	int error=0;
	for (int i = 0;i < getLength(guessed);i++)
	{
		if (findChar(word, guessed[i]) == -1)
		{
			error++;
		}
	}
	return error;
}

int main()
{
	srand(time(0));
	string guesses;
	string wordToguess;
	wordToguess = loadWords("words.txt");
	int tries = 0;
	bool win = false;

	do
	{
		system("cls");

		cout << "\033[1;36m";
		printMessage("HANGMAN!");
		cout << "\033[0m";  

		drawHangman(tries);
		cout << "\033[1;33m";
		printMessage("AVAILABLE LETTERS");
		cout << "\033[0m";

		printAvaliableLetters(guesses);
		cout << "\033[1;35m";
		printMessage("GUESS THE WORD!");
		cout << "\033[0m";

		win = printWordandcheckWin(wordToguess, guesses);

		if (win)
		{
			break;
		}

		char x;
		cout << ">";
		cin >> x;

		if (x >= 'a' && x <= 'z')
		{
			x = x - 32;
		}

		if (findChar(guesses, x) == -1)
		{
			guesses += x;
		}

		tries = triesLeft(wordToguess, guesses);

	} while (tries < 10);

	if (win)
	{
		cout << "\033[1;32m"; 
		printMessage("YOU WON!");
		cout << "\033[0m";
	}
	else
	{
		cout << "\033[1;31m";  
		printMessage("YOU LOST");
		cout << "\033[0m";
	}

	return 0;
}
