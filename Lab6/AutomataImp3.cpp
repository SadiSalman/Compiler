#include <iostream>
#include <set>
#include <string>

using namespace std;

enum State { S1, S2};

//a(a+b)* + b*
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
                if (c == 'a' || c == '\n') current = S1;
                else if (c == 'b') current = S2;
                else { cout << "Rejected\n"; return; }
                break;

            case S2:
                if (c == 'a' || c == 'b') current = S2;
                else { cout << "Rejected\n"; return; }
                break;
            default:
                cout << "Rejected\n"; 
                break;
        }
    }

    if (current == S1 || current == S2)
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
