#include <iostream>

using namespace std;

void findComments(const string& input) 
{
    size_t pos = 0;
    bool foundComment = false;
    int length = input.length();
    while (pos < length) 
    {
        if( pos + 1 < length && input[pos] == '/' && input[pos + 1] == '/') 
        {
            foundComment = true;
            size_t start = pos;
            pos += 2;
            while (pos < length && input[pos] != '\n') 
            {
                pos++;
            }
            cout << "Single-line comment: " << input.substr(start, pos - start) << endl;
        } 
        else if (pos + 1 < length && input[pos] == '/' && input[pos + 1] == '*') 
        {
            foundComment = true;
            size_t start = pos;
            pos += 2;
            while (pos + 1 < length && !(input[pos] == '*' && input[pos + 1] == '/')) 
            {
                pos++;
            }
            if (pos + 1 < length) 
            {
                pos += 2;
                cout << "Multi-line comment: " << input.substr(start, pos - start) << endl;
            } 
            else 
            {
                cout << "Unterminated multi-line comment starting at position " << start << endl;
                return;
            }
        } 
        else
        {
            pos ++;
        }
    }
    if(!foundComment)
    {
        cout << "No comment found!"<< endl;
    }
}

int main()
{
    string input = "// This is a sample input with comments\n"
                   "int main() {\n"
                   "    // This is a single-line comment\n"
                   "    /* This is a multi-line comment\n"
                   "       that spans multiple lines */\n"
                   "    return 0;\n"
                   "}";
    //string input = "abc";
    //cout << "Enter your input: ";
    //cin >> input;

    if (input.empty()) 
    {
        cout << "Input is empty" << endl;
        return 0;
    }
    findComments(input);
    return 0;
}