#include <iostream>
#include <string>
#include <set>
using namespace std;

enum State { S1, S2, S3, S4, S5, S6, S7, S8, S9, S10, S11, S12, S13, DEAD};

//(ba+b)*a(a+ba(a+b))*
void checkValidity(const string& input)
{
    set<char> validChars = {'a', 'b'};
    for (char c : input) 
    {
        if (!validChars.count(c))
        {
            cout << "Invalid input. Only 'a' and 'b' are allowed.\n";
            return;
        }
    }
}
void checkAutomaton(const string& input) 
{
    State current = S1;

    for (char c : input) 
    {
        switch (current) 
        {
            case S1:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S3;
                else current = DEAD;
                break;

            case S2:
                if (c == 'a') current = S3;
                else if (c == 'b') current = S4;
                else current = DEAD;
                break;

            case S3:
                if (c == 'a') current = S6;
                else if (c == 'b') current = S5;
                else current = DEAD;
                break;

            case S4:
                if (c == 'a') current = S13;
                else if (c == 'b') current = DEAD;
                else current = DEAD;
                break;

            case S5:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S5;
                else current = DEAD;
                break;

            case S6:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S8;
                else current = DEAD;
                break;

            case S7:
                if (c == 'a') current = S8;
                else if (c == 'b') current = S5;
                else current = DEAD;
                break;

            case S8:
                if (c == 'a') current = S9;
                else if (c == 'b') current = S10;
                else current = DEAD;
                break;

            case S9:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S4;
                else current = DEAD;
                break;

            case S10:
                if (c == 'a') current = S11;
                else if (c == 'b') current = S12;
                else current = DEAD;
                break;

            case S11:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S10;
                else current = DEAD;
                break;

            case S12:
                if (c == 'a') current = S9;
                else if (c == 'b') current = S5;
                else current = DEAD;
                break;
            case S13:
                if (c == 'a') current = S2;
                else if (c == 'b') current = S2;
                else current = DEAD;
                break;
            case DEAD:
                cout << "Rejected" << "\n"; 
                return;
            default:
                current = DEAD;
                break;
        }
    }
    if (current == S2 || current == S6 || current == S8 || current == S9 || current == S10 || current == S11)
        cout << "Accepted\n";
    else
        cout << "Rejected\n";
}   
int main() 
{
    bool running = true;
    cout << "\nEnter your input string: ";
    string input;
    getline(cin, input);
    checkValidity(input);
    checkAutomaton(input);
    while (running)
    {
        cout << "\nDo you want to enter another string? (y/n): ";
        string choice;
        getline(cin, choice);
        if (choice == "y" || choice == "Y") 
        {
            cout << "\nEnter your input string: ";
            getline(cin, input);
            checkValidity(input);
            checkAutomaton(input);
        } 
        else if (choice == "n" || choice == "N") 
        {
            running = false;
        } 
        else 
        {
            cout << "\nInvalid choice. Please enter 'y' or 'n'.";
        }
    }
    return 0;
}