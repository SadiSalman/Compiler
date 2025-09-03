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
        if (isspace(ch)) 
        {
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
        } 
        else if (tokens[i].value == ")") 
        {
            parenLevel--;
            if (parenLevel == 0) inParams = false;
        } 
        else if (tokens[i].value == "{") 
        {
            braceLevel++;
            inBody = true;
        } 
        else if (tokens[i].value == "}") 
        {
            braceLevel--;
            if (braceLevel == 0 && inBody) return i;
        } 
        else if (tokens[i].value == ";" && !inParams && !inBody) 
        {
            return i;
        }
        i++;
    }
    return string::npos;
}

void detectFunctions() 
{
    for (size_t i = 0; i < tokens.size(); ++i) 
    {
        if (tokens[i].type == "Return Type" &&
            i + 1 < tokens.size() && tokens[i + 1].type == "Identifier" &&
            i + 2 < tokens.size() && tokens[i + 2].value == "(") 
            {

            string returnType = tokens[i].value;
            string name = tokens[i + 1].value;
            size_t j = i + 3;
            int parenLevel = 1;

            vector<pair<string, string>> paramList;
            string paramType = "", paramName = "";
            bool expectType = true;

            while (j < tokens.size() && parenLevel > 0) 
            {
                if (tokens[j].value == "(") parenLevel++;
                else if (tokens[j].value == ")") parenLevel--;

                if (parenLevel > 0) {
                    if (tokens[j].value == ",") 
                    {
                        if (!paramType.empty() && !paramName.empty()) 
                        {
                            paramList.push_back({paramType, paramName});
                            paramType = paramName = "";
                            expectType = true;
                        } 
                        else 
                        {
                            invalidFunctions.push_back(InvalidFunction("Malformed parameter", returnType + " " + name));
                            i = j;
                            break;
                        }
                    } 
                    else 
                    {
                        if (expectType && isReturnType(tokens[j].value)) 
                        {
                            paramType = tokens[j].value;
                            expectType = false;
                        } 
                        else if (!expectType && isIdentifier(tokens[j].value)) 
                        {
                            paramName = tokens[j].value;
                        } 
                        else 
                        {
                            invalidFunctions.push_back(InvalidFunction("Invalid parameter format", returnType + " " + name));
                            i = j;
                            break;
                        }
                    }
                }
                j++;
            }

            if (!paramType.empty() || !paramName.empty()) 
            {
                if (!paramType.empty() && !paramName.empty()) 
                {
                    paramList.push_back({paramType, paramName});
                } 
                else 
                {
                    invalidFunctions.push_back(InvalidFunction("Incomplete parameter declaration", returnType + " " + name + "(...)"));
                    i = j;
                    continue;
                }
            }

            if (j >= tokens.size()) 
            {
                invalidFunctions.push_back(InvalidFunction("Unmatched parentheses", returnType + " " + name));
                continue;
            }

            string parameters = "";
            for (const auto& p : paramList) 
            {
                parameters += p.first + " " + p.second + ", ";
            }
            if (!parameters.empty()) parameters.pop_back(), parameters.pop_back();

            if (tokens[j].value == ";") 
            {
                functions.push_back(Function{returnType, name, parameters, ""});
                i = j;
                continue;
            } 
            else if (tokens[j].value == "{") 
            {
                j++;
                int braceLevel = 1;
                string body = "";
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
                i = j;
                continue;
            } 
            else 
            {
                invalidFunctions.push_back(InvalidFunction("Missing function terminator", returnType + " " + name));
                i = j;
                continue;
            }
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
    string fullCode = "", line = "";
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
