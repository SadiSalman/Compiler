#include <iostream>

using namespace std;
int main() 
{
    string input;
    cout << "Enter an input: ";
    cin >> input;

    int length = input.length();
    if (length == 0) 
    {
        cout << "Input is empty" << endl;
        return 0;
    }

    int operatorCount = 0;
    for(int i = 0; i < length; i++) 
    {
        char c = input[i];

        bool isOperator = false;
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '=')
        {
            isOperator = true;
            operatorCount++;
        }
        if (isOperator) 
        {
            cout << "Operator " << operatorCount << ": " << c << endl;
            isOperator = false;
        }
    }
    return 0;
}   