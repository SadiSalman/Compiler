#include <iostream>
#include <string>

using namespace std;

bool containsSpecialChar(const string& str) 
{
    string specials = " $@#%^&*()-+={}[]|\\:;\"\'<>,.?/";
    for (char c : str) {
        if (specials.find(c) != string::npos)
            return true;
    }
    return false;
}


int main()
{
    string input;
    cout << "Enter your input: ";
    cin >> input;

    int length = input.length();
    if (length == 0) 
    {
        cout << "Input is empty" << endl;
        return 0;
    }

    bool isValid = true;
    char numbers[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

    for(int i = 0; i < 10; i++) 
    {
        if (input[0] == numbers[i]) 
        {
            cout << "Identifier cannot start with a number." << endl;
            isValid = false;
            break;
        }
    }
    if (containsSpecialChar(input)) 
    {
        cout << "Identifier cannot contain special characters." << endl;
        isValid = false;
    }

    if (isValid) 
    {
        cout << input << " is a valid identifier." << endl;
    } 
    else 
    {
        cout << input << " is not a valid identifier." << endl;
    }

}