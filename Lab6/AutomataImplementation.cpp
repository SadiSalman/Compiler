#include <iostream>
#include <string>

using namespace std;

enum State { START, A_STATE, B_STATE, REJECT };

void automatonCheck(const string& input) 
{
    State current = START;

    for (char c : input) 
    {
        switch (current) 
        {
            case START:
                if (c == 'a') current = A_STATE;
                else if (c == 'b') current = B_STATE;
                else current = REJECT;
                break;

            case A_STATE:
                if (c == 'a' || c == 'b') current = A_STATE;
                else current = REJECT;
                break;

            case B_STATE:
                if (c == 'b') current = B_STATE;
                else current = REJECT;
                break;

            case REJECT:
                cout << "Rejected: " << c << "\n";
                return;
        }
    }

    if (current == A_STATE || current == B_STATE || input.empty())
        cout << "Accepted\n";
    else
        cout << "Rejected\n";
}

int main()
{
    cout << "\nEnter your input string: ";
    string input;
    getline(cin, input);
    automatonCheck(input);
}
