#include <iostream>
#include <conio.h> 
using namespace std;

// helper fucntion
int getLength(char *str)
{
    int count = 0;
    while (str[count] != '\0')
    {
        count++;
    }
    return count;
}

bool isPalindrome(char* str)
{
    int len = getLength(str);
    char* start = str;            
    char* end = str + len - 1;    

    while (start < end)
    {
        if (*start != *end)
        {
            return false;
        }
        start++;
        end--;
    }
    return true;
}

int main()
{
    char* word = new char[100];

    cout << "\033[36;1m";
    cout << "========================================\n";
    cout << "       WELCOME TO PALINDROME CHECKER!   \n";
    cout << "========================================\n";
    cout << "\033[0m";

    cout << "\033[33m"; 
    cout << "A palindrome is a word which remains the same if we reverse it.\n";
    cout << "Think and try it yourself!\n\n";
    cout << "\033[0m"; 

    cout << "\033[35m"; 
    cout << "Type the word to check now,\n";
    cout << "Or press ESC to end now\n";
    cout << "\033[0m"; 

    while (true)
    {
        cout << "\033[36m";
        cout << "\nEnter a word to check: ";
        cout << "\033[0m"; 
        cin >> word;

        if (isPalindrome(word))
        {
            cout << "\033[32;1m"; 
            cout << "YAY Palindrome\n";
        }
        else
        {
            cout << "\033[31;1m";
            cout << "NAY Not Palindrome\n";
        }
        cout << "\033[0m";

        cout << "\033[33m"; 
        cout << "\nGREAT!\nIf you want to continue then press any key\n";
        cout << "If you want to exit then press ESC\n";
        cout << "\033[0m"; 

        char ch = _getch();
        if (ch == 27)
        {
            break;
        }
        cout << "\n";
    }

    cout << "\033[35m"; 
    cout << "\n========================================\n";
    cout << "           CHECKER ENDED! GOOD BYE         \n";
    cout << "========================================\n";
    cout << "\033[0m"; 

    delete[] word;
    return 0;
}
