#include <iostream>

using namespace std;

int main() 
{
    string input;
    cout << "Enter an input: ";
    cin >> input;

    try
    {
        double numericValue = stod(input);
        cout << input << " is numeric" << endl;
    }
    catch(exception& e)
    {
        cout << input << " is not numeric" << endl;
    }
}