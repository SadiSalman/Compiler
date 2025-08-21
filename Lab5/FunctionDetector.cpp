#include <iostream>
#include <fstream>
#include <vector>
#include <set>
using namespace std;

set<string> keywords = {"if", "else", "while", "for", "return", "int", "float", "double", "char",
    "void", "class", "public", "private", "protected", "static", "const", "new", "delete",
    "try", "catch", "throw", "namespace", "using", "template"};

set<string> returnTypes = {"int", "float", "double", "char", "void"};
set<char> symbols = {'(', ')', '{', '}', ';', ','};

bool isKeyword(const string& word) { return keywords.count(word); }
bool isReturnType(const string& word) { return returnTypes.count(word); }
bool isIdentifier(const string& word) {
    if (word.empty() || isKeyword(word) || isdigit(word[0])) return false;
    for (char ch : word) if (!isalnum(ch) && ch != '_') return false;
    return true;
}

string getTokenType(const string& token) 
{
    if (isReturnType(token)) return "Return Type";
    if (isKeyword(token)) return "Keyword";
    if (isIdentifier(token)) return "Identifier";
    if (token.length() == 1 && symbols.count(token[0])) return "Symbol";
    return "Unknown";
}

struct Token 
{
    string type;
    string value;
    Token(string t, string v) : type(t), value(v) {}
};

vector<Token> tokens;

void tokenize(const string& line) {
    string current = "";
    for (char ch : line) {
        if (isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(Token(getTokenType(current), current));
                current.clear();
            }
        } else if (symbols.count(ch)) {
            if (!current.empty()) {
                tokens.push_back(Token(getTokenType(current), current));
                current.clear();
            }
            tokens.push_back(Token("Symbol", string(1, ch)));
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        tokens.push_back(Token(getTokenType(current), current));
    }
}

struct Function 
{
    string returnType;
    string name;
    string parameters;
    string body;
};
struct InvalidFunction 
{
    string reason;
    string snippet;
    InvalidFunction(string r, string s) : reason(r), snippet(s) {}
};

vector<Function> functions;
vector<InvalidFunction> invalidFunctions;

void detectFunctions() 
{
    size_t i = 0;
    while (i < tokens.size()) 
    {
        if (tokens[i].type == "Return Type" &&
            i + 1 < tokens.size() && tokens[i + 1].type == "Identifier") 
        {
            string returnType = tokens[i].value;
            string name = tokens[i + 1].value;
            string parameters = "";
            string body = "";
            string snippet = returnType + " " + name;
            size_t j = i + 2;

            if (j >= tokens.size() || tokens[j].value != "(") {
                invalidFunctions.push_back(InvalidFunction("Missing opening parenthesis", snippet));
                i = j; // Skip ahead
                continue;
            }

            snippet += " (";
            j++;
            int parenLevel = 1;
            while (j < tokens.size() && parenLevel > 0) {
                if (tokens[j].value == "(") parenLevel++;
                else if (tokens[j].value == ")") parenLevel--;
                if (parenLevel > 0) {
                    parameters += tokens[j].value + " ";
                    snippet += tokens[j].value + " ";
                }
                j++;
            }

            if (parenLevel != 0) {
                invalidFunctions.push_back(InvalidFunction("Unmatched parentheses in parameter list", snippet));
                while (j < tokens.size() && tokens[j].value != ";" && tokens[j].value != "{") j++;
                i = j;
                continue;
            }

            snippet += ")";

            if (j >= tokens.size()) {
                invalidFunctions.push_back(InvalidFunction("Missing function terminator (; or {)", snippet));
                i = j;
                continue;
            }

            if (tokens[j].value == ";") {
                functions.push_back(Function{returnType, name, parameters, ""});
                i = j + 1;
            } 
            else if (tokens[j].value == "{") {
                snippet += " {";
                j++;
                int braceLevel = 1;
                while (j < tokens.size() && braceLevel > 0) {
                    if (tokens[j].value == "{") braceLevel++;
                    else if (tokens[j].value == "}") braceLevel--;
                    if (braceLevel > 0) {
                        body += tokens[j].value + " ";
                        snippet += tokens[j].value + " ";
                    }
                    j++;
                }

                if (braceLevel != 0) {
                    invalidFunctions.push_back(InvalidFunction("Unmatched braces in function body", snippet));
                    while (j < tokens.size() && tokens[j].value != "}") j++;
                    i = j + 1;
                } else {
                    functions.push_back(Function{returnType, name, parameters, body});
                    i = j;
                }
            } 
            else {
                invalidFunctions.push_back(InvalidFunction("Unexpected token after parameters", snippet + " " + tokens[j].value));
                while (j < tokens.size() && tokens[j].value != ";" && tokens[j].value != "{") j++;
                i = j;
            }
        } 
        else {
            i++;
        }
    }
}


void printFunctions() {
    for (size_t i = 0; i < functions.size(); i++) {
        cout << "Function " << i + 1 << ":\n" << functions[i].returnType << " " 
            << functions[i].name << "(" << functions[i].parameters << ")";
        if (!functions[i].body.empty())
        {
            cout << "\n{\n" << "\t" << functions[i].body << "\n}"<< endl;
        }
        else
        {
            cout << ";\n\n";
        }
    }
}

void printInvalidFunctions() 
{
    for (size_t i = 0; i < invalidFunctions.size(); i++) 
    {
        cout << "Invalid Function " << i + 1 << ": " << invalidFunctions[i].snippet << endl;
        cout << "Reason: " << invalidFunctions[i].reason << "\n\n";
    }
}


int main() 
{
    string inputfile = "C:\\Users\\HP\\OneDrive\\Documents\\GitHub\\Compiler\\Lab5\\input.txt";
    ifstream file(inputfile);
    if (!file.is_open()) 
    {
        cout << "Error opening file: " << inputfile << endl;
        return 1;
    }
    string fullCode = "";
    string line = "";
    while (getline(file, line)) 
    {
        fullCode += line + "\n";
    }
    tokenize(fullCode);

    file.close();
    detectFunctions();
    printFunctions();
    printInvalidFunctions();
    return 0;
}