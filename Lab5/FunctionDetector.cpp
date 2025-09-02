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
bool isIdentifier(const string& word) 
{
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

void tokenize(const string& line) 
{
    string current = "";
    for (char ch : line) 
    {
        if (isspace(ch)) {
            if (!current.empty()) 
            {
                tokens.push_back(Token(getTokenType(current), current));
                current.clear();
            }
        } 
        else if (symbols.count(ch)) 
        {
            if (!current.empty()) 
            {
                tokens.push_back(Token(getTokenType(current), current));
                current.clear();
            }
            tokens.push_back(Token("Symbol", string(1, ch)));
        } 
        else 
        {
            current += ch;
        }
    }
    if (!current.empty()) 
    {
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

size_t findFunctionEnd(size_t start) 
{
    size_t i = start;
    int parenLevel = 0, braceLevel = 0;
    bool inParams = false, inBody = false;

    while (i < tokens.size()) 
    {
        if (tokens[i].value == "(") 
        {
            parenLevel++;
            inParams = true;
        } else if (tokens[i].value == ")") 
        {
            parenLevel--;
            if (parenLevel == 0) inParams = false;
        } else if (tokens[i].value == "{") 
        {
            braceLevel++;
            inBody = true;
        } else if (tokens[i].value == "}") 
        {
            braceLevel--;
            if (braceLevel == 0 && inBody) return i;
        } else if (tokens[i].value == ";" && !inParams && !inBody) 
        {
            return i; 
        }
        i++;
    }
    return string::npos; 
}

bool isValidParameterList(const string& paramStr) 
{
    vector<string> paramTokens;
    string current = "";
    for (char ch : paramStr) 
    {
        if (isspace(ch)) 
        {
            if (!current.empty()) 
            {
                paramTokens.push_back(current);
                current.clear();
            }
        } 
        else 
        {
            current += ch;
        }
    }
    if (!current.empty()) paramTokens.push_back(current);

    if (paramTokens.size() % 2 != 0) return false;

    for (size_t i = 0; i < paramTokens.size(); i += 2) 
    {
        string type = paramTokens[i];
        string name = paramTokens[i + 1];

        if (!isReturnType(type)) return false;
        if (!isIdentifier(name)) return false;
    }

    return true;
}


void detectFunctions() 
{
    for (size_t i = 0; i < tokens.size(); ++i) 
    {
        if (tokens[i].type == "Return Type" &&
            i + 1 < tokens.size() && tokens[i + 1].type == "Identifier" &&
            i + 2 < tokens.size() && tokens[i + 2].value == "(") 
        {
            size_t end = findFunctionEnd(i);
            if (end == string::npos) {
                string snippet = tokens[i].value + " " + tokens[i + 1].value;
                invalidFunctions.push_back(InvalidFunction("Could not find function end", snippet));
                continue;
            }

            string returnType = tokens[i].value;
            string name = tokens[i + 1].value;
            string parameters = "", body = "";
            size_t j = i + 3;
            int parenLevel = 1;
            while (j < tokens.size() && parenLevel > 0) 
            {
                if (tokens[j].value == "(") parenLevel++;
                else if (tokens[j].value == ")") parenLevel--;
                if (parenLevel > 0) parameters += tokens[j].value + " ";
                j++;
            }

            if (j >= tokens.size()) 
            {
                invalidFunctions.push_back(InvalidFunction("Unmatched parentheses", returnType + " " + name));
                continue;
            }

            if (!isValidParameterList(parameters)) 
            {
                string snippet = returnType + " " + name + "(" + parameters + ")";
                invalidFunctions.push_back(InvalidFunction("Invalid parameter list", snippet));
                i = j;
                continue;
            }


            if (j >= tokens.size() || (tokens[j].value != ";" && tokens[j].value != "{")) 
            {
                invalidFunctions.push_back(InvalidFunction("Missing function terminator", returnType + " " + name + "(" + parameters + ")"));
                i = j != string::npos ? j : i + 1;
                continue;
            }

            if (tokens[j].value == ";") 
            {
                functions.push_back(Function{returnType, name, parameters, ""});
            } 
            else if (tokens[j].value == "{") 
            {
                j++;
                int braceLevel = 1;
                while (j < tokens.size() && braceLevel > 0) 
                {
                    if (tokens[j].value == "{") braceLevel++;
                    else if (tokens[j].value == "}") braceLevel--;
                    if (braceLevel > 0) body += tokens[j].value + " ";
                    j++;
                }

                if (braceLevel != 0) 
                {
                    invalidFunctions.push_back(InvalidFunction("Unmatched braces", returnType + " " + name));
                } 
                else 
                {
                    functions.push_back(Function{returnType, name, parameters, body});
                }
            } 
            else 
            {
                invalidFunctions.push_back(InvalidFunction("Unexpected token after parameters", returnType + " " + name));
            }

            i = end;
        }
    }
}

void printFunctions() 
{
    for (size_t i = 0; i < functions.size(); i++) 
    {
        const Function& f = functions[i];
        cout << "Function " << i + 1 << " (" 
             << (f.body.empty() ? "Declaration" : "Declaration with definition") << "):\n";
        cout << f.returnType << " " << f.name << "(" << f.parameters << ")";
        if (!f.body.empty())
        {
            cout << "\n{\n\t" << f.body << "\n}" << endl;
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