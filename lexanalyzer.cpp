#include <bits/stdc++.h>

using namespace std;

struct Token{
    string type;
    string lexeme;
    int line;
};

struct Symbol{
    string type;
    int firstLine;
};

// Check whether character can start an operator
bool isOperatorStart(char c){
    string operators = "+-*/%=<>!&|";
    return operators.find(c) != string::npos;
}

// Get operator
string getOperator(const string &s, int pos){
    // Two-character operators
    if (pos + 1 < (int)s.length()){
        string two = s.substr(pos, 2);

        if (two == "==" || two == "!=" || two == "<=" || two == ">=" || two == "++" || two == "--" || two == "&&" || two == "||"){
            return two;
        }
    }

    // Single-character operator
    if (isOperatorStart(s[pos]))
        return string(1, s[pos]);

    return "";
}

int main()
{
    ifstream file("input.c");

    if (!file){
        cout << "Cannot open input.txt\n";
        return 1;
    }

    vector<Token> tokens;
    vector<string> errors;
    map<string, Symbol> symbolTable;

    // Line-wise token count
    map<int, int> lineTokenCount;
    // Total token count
    int totalTokens = 0;

    // KEYWORDS

    map<string, bool> keywords = {
        {"int", true},
        {"float", true},
        {"double", true},
        {"char", true},
        {"void", true},
        {"if", true},
        {"else", true},
        {"while", true},
        {"for", true},
        {"return", true},
        {"break", true},
        {"continue", true}};

    // DELIMITERS

    string delimiters = ";,(){}[]";

    // REGEX
    // Valid identifier
    regex identifierRegex("^[A-Za-z_][A-Za-z0-9_]*$");
    // Valid integer or floating-point constant
    regex constantRegex("^[0-9]+(\\.[0-9]+)?$");

    // VARIABLES
    string line;
    int lineNo = 0;

    // Used for multiline comments
    bool insideComment = false;

    // READ FILE LINE BY LINE
    while (getline(file, line)){
        lineNo++;
        int i = 0;
        while (i < (int)line.length()){
            // INSIDE MULTILINE COMMENT

            if (insideComment){
                size_t endComment = line.find("*/", i);

                if (endComment == string::npos){
                    // Entire remaining line is comment
                    i = line.length();
                    continue;
                }
                // Comment ends
                i = endComment + 2;
                insideComment = false;
                continue;
            }

            char ch = line[i];

            // WHITESPACE
            if (isspace(ch)){
                i++;
                continue;
            }

            // COMMENTS
            if (ch == '/' && i + 1 < (int)line.length()){
                // Single-line comment
                if (line[i + 1] == '/'){
                    // Ignore the rest of this line
                    break;
                }

                // Multiline comment
                if (line[i + 1] == '*'){
                    insideComment = true;
                    i += 2;
                    continue;
                }
            }

            // IDENTIFIER / KEYWORD
            if (isalpha(ch) || ch == '_'){
                string lexeme;

                while (i < (int)line.length() && (isalnum(line[i]) || line[i] == '_')){
                    lexeme += line[i];
                    i++;
                }

                // Keyword
                if (keywords.count(lexeme)){
                    tokens.push_back({"KEYWORD",lexeme,lineNo});
                    lineTokenCount[lineNo]++;
                    totalTokens++;
                }

                // Identifier
                else if (regex_match(lexeme, identifierRegex)){
                    tokens.push_back({"IDENTIFIER",lexeme,lineNo});
                    lineTokenCount[lineNo]++;
                    totalTokens++;

                    // Add to symbol table
                    if (!symbolTable.count(lexeme)){
                        symbolTable[lexeme] = {"Identifier",lineNo};
                    }
                }
            }

            // NUMBER / CONSTANT
            else if (isdigit(ch)){
                string lexeme;
                /*
                 * Consume the complete possible
                 * numeric-like lexeme.
                 *
                 * This makes:
                 *
                 * 123hello
                 * 12.34.56
                 * 123.45abc
                 *
                 * one complete invalid lexeme.
                 */
                while (i < (int)line.length() && (isalnum(line[i]) || line[i] == '_' || line[i] == '.')){
                    lexeme += line[i];
                    i++;
                }

                // Valid integer / floating-point constant
                if (regex_match(lexeme, constantRegex)){
                    tokens.push_back({"CONSTANT",lexeme,lineNo});
                    lineTokenCount[lineNo]++;
                    totalTokens++;

                    // Add to symbol table
                    if (!symbolTable.count(lexeme)){
                        symbolTable[lexeme] = {"Constant",lineNo};
                    }
                }
                else{
                    // Entire lexeme is considered one error
                    errors.push_back("[ERROR] Line " + to_string(lineNo) + ": Invalid Lexeme '" + lexeme + "'");
                }
            }

            // OPERATOR
            else if (isOperatorStart(ch)){
                string op = getOperator(line, i);

                if (!op.empty()){
                    tokens.push_back({"OPERATOR",op,lineNo});
                    lineTokenCount[lineNo]++;
                    totalTokens++;
                    i += op.length();
                }
                else{
                    errors.push_back("[ERROR] Line " +to_string(lineNo) + ": Invalid Operator '" + string(1, ch) + "'");
                    i++;
                }
            }

            // DELIMITER
            else if (delimiters.find(ch) != string::npos){
                tokens.push_back({"DELIMITER",string(1, ch),lineNo});
                lineTokenCount[lineNo]++;
                totalTokens++;
                i++;
            }

            // INVALID CHARACTER
            else{
                errors.push_back("[ERROR] Line " + to_string(lineNo) + ": Invalid Lexical Character '" + string(1, ch) + "'");
                i++;
            }
        }
    }

    // TOKEN TABLE
    cout << "\n";
    cout << "================ TOKENS ================\n\n";
    cout << left<< setw(15) << "TOKEN"<< setw(20) << "LEXEME"<< "LINE\n";
    cout << "----------------------------------------\n";

    for (const auto &t : tokens){
        cout << left<< setw(15) << t.type<< setw(20) << t.lexeme<< t.line << "\n";
    }

    // TOKEN COUNT
    cout << "\n";
    cout << "============ TOKEN COUNT ==============\n\n";

    for (const auto &entry : lineTokenCount){
        cout << "Line "<< entry.first<< " : "<< entry.second<< " token(s)\n";
    }

    cout << "\nTotal Tokens : "<< totalTokens << "\n";

    // SYMBOL TABLE
    cout << "\n";
    cout << "============ SYMBOL TABLE =============\n\n";
    cout << left<< setw(20) << "SYMBOL"<< setw(15) << "TYPE"<< "FIRST LINE\n";
    cout << "----------------------------------------\n";

    for (const auto &entry : symbolTable){
        cout << left<< setw(20) << entry.first<< setw(15) << entry.second.type<< entry.second.firstLine << "\n";
    }

    // LEXICAL ERRORS
    cout << "\n";
    cout << "=========== LEXICAL ERRORS ============\n\n";

    if (errors.empty()){
        cout << "No lexical errors found.\n";
    }
    else{
        for (const string &error : errors){
            cout << error << "\n";
        }
    }
    cout << "\n========================================\n";
    return 0;
}