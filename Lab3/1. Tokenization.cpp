#include <iostream>
#include <fstream>
#include <set>

using namespace std;

set<string> keywords = {
    "if", "else", "while", "for", "return", "int", "float", "double", "char",
    "void", "class", "public", "private", "protected", "static", "const", "new", "delete",
    "try", "catch", "throw", "namespace", "using", "template"};

set<char> operators = {'+', '-', '*', '/', '%', '=', '!', '<', '>', '&', '|', '^'};

bool isKeyword(const string& word) 
{
    if(keywords.find(word) != keywords.end()) 
    {
        return true;
    }
    return false;
}
bool isOperator(char c)
{
    if(operators.find(c) != operators.end()) 
    {
        return true;
    }
    return false;
}
bool isIdentifier(const string& word)
{
    bool isValid = true;
    char numbers[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char specialChars[] = {' ','!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+', '{', '}', '[', ']', ':', ';', '"', '\'', '<', '>', ',', '.', '?', '/', '\\'};

    for(int i = 0; i < 10; i++) 
    {
        if (word[0] == numbers[i]) 
        {
            isValid = false;
            break;
        }
    }
    int length = word.length();

    for(int i = 0; i < length; i++) 
    {
       
        for (int k = 0; k < sizeof(specialChars)/sizeof(specialChars[0]); k++) 
        {
            if (word[i] == specialChars[k]) 
            {
                isValid = false;
                break;
            }
        }
    }

    if (isValid == true) 
    {
        return true;
    } 
    else 
    {
        return false;
    }
}
bool isAlphanumeric(const string& word)
{
    try
    {
        double numericValue = stod(word);
        return true;
    }
    catch(exception& e)
    {
        return false;
    }
}
bool isPunctuation(char c)
{
    string pun = ".,;:!?(){}[]\"";
    for(char p : pun) 
    {
        if (c == p) 
        {
            return true;
        }
    }
    return false;
}

void printToken(const string& token) 
{
    if (isKeyword(token)) 
    {
        cout << "Keyword: " << token << endl;
    } 
    else if (isIdentifier(token)) 
    {
        cout << "Identifier: " << token << endl;
    } 
    else if (isAlphanumeric(token)) 
    {
        cout << "Alphanumeric: " << token << endl;
    } 
    else if(isOperator(token[0])) 
    {
        cout << "Operator: " << token << endl;
    } 
    else if (isPunctuation(token[0])) 
    {
        cout << "Punctuation: " << token << endl;
    } 
    else
    {
        cout << "Error! Cannot identify the token: " << token << endl;
    }
}


int main() 
{
    string inputfile = "C:\\Users\\HP\\OneDrive\\Documents\\GitHub\\Compiler\\Lab3\\input.txt";
    ifstream file(inputfile);
    if (!file.is_open()) 
    {
        cout << "Error opening file: " << inputfile << endl;
        return 1;
    }

    int lineCount = 0;
    string line;
    string token = "";
    while (getline(file, line)) 
    {
        cout << endl << "Line " << lineCount+1 << ": " << line << endl;
        for (int i = 0; i < line.length(); i++) 
        {
            if (line[i] != ' ') 
            {
                token += line[i];
            } 
            else 
            {
                if (token != "") 
                {
                    printToken(token);
                    token = "";
                }
            }
        }
        if (token != "") 
        {
            printToken(token);
        }
        lineCount++;
        token = "";
    }

    file.close();

    return 0;
}