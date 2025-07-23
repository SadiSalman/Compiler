#include <iostream>
#include <string>

using namespace std;

int main()
{
    string input;
    cout << "Enter your input: ";
    getline(cin, input);

    int length = input.length();
    if (length == 0) 
    {
        cout << "Input is empty" << endl;
        return 0;
    }

    bool isValid = true;
    char numbers[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char specialChars[] = {' ','!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+', '{', '}', '[', ']', ':', ';', '"', '\'', '<', '>', ',', '.', '?', '/', '\\'};

    for(int i = 0; i < 10; i++) 
    {
        if (input[0] == numbers[i]) 
        {
            cout << "Identifier cannot start with a number." << endl;
            isValid = false;
            break;
        }
    }

    for(int i = 0; i < length; i++) 
    {
       
        for (int k = 0; k < sizeof(specialChars)/sizeof(specialChars[0]); k++) 
        {
            if (input[i] == specialChars[k]) 
            {
                cout << "Invalid character found: " << input[i] << endl;
                isValid = false;
                break;
            }
        }
    }

    if (isValid == true) 
    {
        cout << input << " is a valid identifier." << endl;
    } 
    else 
    {
        cout << input << " is not a valid identifier." << endl;
    }
    return 0;
}