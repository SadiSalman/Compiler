#include <iostream>
#include <fstream>
#include <set>
using namespace std;

set<string> keywords = {"if", "else", "while", "for", "return", "int", "float", "double", "char",
    "void", "class", "public", "private", "protected", "static", "const", "new", "delete",
    "try", "catch", "throw", "namespace", "using", "template"};

set<char> operators = {'+', '-', '*', '/', '%', '=', '!', '<', '>', '&', '|', '^'};

set<char> punctuation = {'.', ',', ';', ':', '!', '?'};

set<char> numeric = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

set<string> returnTypes = {"int", "float", "double", "char", "void"};

set<char> specialChars = {' ', '!', '@', '#', '$', '%', '^', '&', '*', '(', ')'
    , '-', '=', '+', '{', '}', '[', ']', ':', ';', '"', '\'', '<', '>', ',', '.', '?', '/', '\\'};

bool isKeyword(const string& word)
{
    if(keywords.count(word))
    {
        return true;
    }
    return false;
}

bool isIdentifier(const string& word)
{
    bool isValid = true;
    if (word.empty())
    {
        isValid = false;
    }
    if(numeric.count(word[0]))
    {
        isValid = false;
    }
    if(keywords.count(word))
    {
        isValid = false;
    }
    for (char ch : word) 
    {
        if (specialChars.count(ch))
        {
            isValid = false;
            break;
        }
    }

    return isValid;
}

bool isReturnType(const string& word)
{
    if (word.empty())
    {
        return false;
    }
    if(returnTypes.count(word))
    {
        return true;
    }
    else
    {
        return false;
    }
}


string tokens[100];

int findEnd() 
{
    int i = 0;
    while (i < 100 && tokens[i] != "") 
    {
        i++;
    }
    return (i == 0) ? -1 : i - 1;
}


bool functionDeclared()
{
    bool declared = false;
    int endIndex = findEnd();
    if(tokens[0] == "")
    {
        return false;
    }
    if(isReturnType(tokens[0]) && isIdentifier(tokens[1]) && tokens[2] == "(" && tokens[endIndex] == ";")
    {
        return true;
    }

    return false;
}

bool functionDefined()
{
    bool defined = false;
    int endIndex = findEnd();
    if(tokens[0] == "")
    {
        return false;
    }
    if(isReturnType(tokens[0]) && isIdentifier(tokens[1]) && tokens[2] == "(" && tokens[endIndex] == "}")
    {
        defined = true;
    }

    return defined;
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
    
    string token = "";
    int tokenCount = 0;
    string line;
    while (getline(file, line)) 
    {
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
                    tokens[tokenCount] = token;
                    token = "";
                    tokenCount++;
                }
            }
        }
        if (token != "") 
        {
            tokens[tokenCount] = token;
            token = "";
            tokenCount++;
        }
        token = "";
    }
    file.close();

    if (functionDeclared())
    {
        cout << "Function is declared." << endl;
    }
     if(functionDefined())
    {
        cout << "Function is defined." << endl;
    }
    else
    {
        cout << "Syntax error" << endl;
    }


    return 0;
}