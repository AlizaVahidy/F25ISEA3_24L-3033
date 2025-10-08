#include <iostream>
using namespace std;

class TicTacToe
{
private:
    char board[3][3];
    char currentPlayer;
    bool gameOver;

public:
    TicTacToe() : currentPlayer('X'), gameOver(false)
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                board[i][j] = ' ';
            }
        }
    }

    void displayBoard()
    {
        cout << "\033[1;36m\nCurrent Board:\033[0m\n"; 
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                cout << " " << board[i][j] << " " << (j < 2 ? "|" : "");
            }
            cout << "\n" << (i < 2 ? "-----------\n" : "");
        }
    }

    bool makeMove(int row, int col)
    {
        if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != ' ')
        {
            cout << "\033[1;31mInvalid move! Try again.\033[0m\n";
            {
                return false;
            }
        }
        board[row][col] = currentPlayer;
        return true;
    }

    bool checkWin()
    {
        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            {
                return true;
            }

            if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            {
                return true;
            }
        }

        if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        {
            return true;
        }

        if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        {
            return true;
        }

        return false;
    }

    bool checkDraw()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    return false;
                }
            }
        }
        return true;
    }

    void playGame()
    {
        cout << "\033[1;33mWelcome to Tic-Tac-Toe!\033[0m\n"; 
        cout << "\033[1;35mX goes first!\033[0m\n"; 

        while (!gameOver)
        {
            displayBoard();
            cout << "\033[1;34mPlayer " << currentPlayer << "'s turn (row 0-2, column 0-2): \033[0m"; 

            int row, col;
            cin >> row >> col;

            if (makeMove(row, col))
            {
                if (checkWin())
                {
                    displayBoard();
                    cout << "\033[1;32mPlayer " << currentPlayer << " wins!\033[0m\n"; 
                    gameOver = true;
                }
                else if (checkDraw())
                {
                    displayBoard();
                    cout << "\033[1;33mIt's a draw!\033[0m\n"; 
                    gameOver = true;
                }
                else
                {
                    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                }
            }
        }
    }
};

int main()
{
    TicTacToe game;
    game.playGame();
    return 0;
}
