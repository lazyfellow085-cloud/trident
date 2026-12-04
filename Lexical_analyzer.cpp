// lexical analyzer




#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>

using namespace std;


// Check whether word is a keyword
bool isKeyword(string word)
{
    vector<string> keywords = {
        "int", "float", "double", "char",
        "if", "else", "for", "while", "do",
        "return", "void", "break", "continue",
        "switch", "case", "default",
        "struct", "long", "short",
        "unsigned", "signed", "const",
        "static"
    };

    for (string x : keywords)
    {
        if (word == x)
        {
            return true;
        }
    }

    return false;
}


// Check whether character is an operator
bool isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '%' || ch == '=' ||
           ch == '<' || ch == '>' || ch == '!';
}


// Check whether character is a delimiter
bool isDelimiter(char ch)
{
    return ch == '(' || ch == ')' ||
           ch == '{' || ch == '}' ||
           ch == '[' || ch == ']' ||
           ch == ';' || ch == ',';
}


// Check whether character is a special symbol
bool isSpecial(char ch)
{
    return ch == '#' || ch == '.' ||
           ch == ':' || ch == '?';
}


int main()
{
    // Open input file
    ifstream file("input.c");

    if (!file)
    {
        cout << "Error: Could not open input.c" << endl;
        return 1;
    }

    char ch;

    // Store lexeme and token type
    vector<pair<string, string>> tokens;

    // Store lexical errors
    vector<string> errors;


    // Read file character by character
    while (file.get(ch))
    {
        // Ignore spaces and new lines
        if (isspace(ch))
        {
            continue;
        }


        // Keyword or Identifier
        if (isalpha(ch) || ch == '_')
        {
            string word;
            word += ch;

            // Read remaining characters of the word
            while (file.peek() != EOF &&
                   (isalnum(file.peek()) || file.peek() == '_'))
            {
                word += file.get();
            }

            // Check keyword
            if (isKeyword(word))
            {
                tokens.push_back({word, "keyword"});
            }
            else
            {
                tokens.push_back({word, "identifier"});
            }
        }


        // Integer or floating point constant
        else if (isdigit(ch))
        {
            string number;
            number += ch;

            int dots = 0;

            // Read digits and decimal point
            while (file.peek() != EOF &&
                   (isdigit(file.peek()) || file.peek() == '.'))
            {
                if (file.peek() == '.')
                {
                    dots++;
                }

                number += file.get();
            }

            // More than one decimal point is invalid
            if (dots > 1)
            {
                tokens.push_back({number, "invalid"});
                errors.push_back("Invalid constant: " + number);
            }
            else
            {
                tokens.push_back({number, "constant"});
            }
        }


        // String constant
        else if (ch == '"')
        {
            string str;
            str += ch;

            bool found = false;

            while (file.get(ch))
            {
                str += ch;

                // Handle escape character
                if (ch == '\\')
                {
                    if (file.get(ch))
                    {
                        str += ch;
                    }

                    continue;
                }

                // Closing quote found
                if (ch == '"')
                {
                    found = true;
                    break;
                }

                // String cannot continue to next line
                if (ch == '\n')
                {
                    break;
                }
            }

            if (found)
            {
                tokens.push_back({str, "string"});
            }
            else
            {
                tokens.push_back({str, "invalid"});
                errors.push_back("Unterminated string: " + str);
            }
        }


        // Character constant
        else if (ch == '\'')
        {
            string str;
            str += ch;

            bool found = false;

            if (file.get(ch))
            {
                str += ch;

                // Handle escape character
                if (ch == '\\')
                {
                    if (file.get(ch))
                    {
                        str += ch;
                    }
                }

                // Read closing quote
                if (file.get(ch))
                {
                    str += ch;

                    if (ch == '\'')
                    {
                        found = true;
                    }
                }
            }

            if (found)
            {
                tokens.push_back({str, "character"});
            }
            else
            {
                tokens.push_back({str, "invalid"});
                errors.push_back(
                    "Invalid character constant: " + str
                );
            }
        }


        // Comments or division operator
        else if (ch == '/')
        {
            char next = file.peek();

            // Single line comment
            if (next == '/')
            {
                file.get();

                while (file.get(ch))
                {
                    if (ch == '\n')
                    {
                        break;
                    }
                }
            }

            // Multi-line comment
            else if (next == '*')
            {
                file.get();

                char previous = 0;
                bool found = false;

                while (file.get(ch))
                {
                    if (previous == '*' && ch == '/')
                    {
                        found = true;
                        break;
                    }

                    previous = ch;
                }

                if (!found)
                {
                    tokens.push_back({"/*", "invalid"});
                    errors.push_back("Unterminated comment");
                }
            }

            // Division operator
            else
            {
                tokens.push_back({"/", "operator"});
            }
        }


        // Operators
        else if (isOperator(ch))
        {
            string op;
            op += ch;

            // Check ==, !=, <= and >=
            if ((ch == '=' || ch == '!' ||
                 ch == '<' || ch == '>') &&
                file.peek() == '=')
            {
                op += file.get();
            }

            // Check ++ and --
            else if ((ch == '+' || ch == '-') &&
                     file.peek() == ch)
            {
                op += file.get();
            }

            // Check +=, -=, *= and %=
            else if ((ch == '+' || ch == '-' ||
                      ch == '*' || ch == '%') &&
                     file.peek() == '=')
            {
                op += file.get();
            }

            tokens.push_back({op, "operator"});
        }


        // Delimiters
        else if (isDelimiter(ch))
        {
            string s;
            s += ch;

            tokens.push_back({s, "delimiter"});
        }


        // Special symbols
        else if (isSpecial(ch))
        {
            string s;
            s += ch;

            tokens.push_back({s, "special symbol"});
        }


        // Invalid symbol
        else
        {
            string invalid;
            invalid += ch;

            tokens.push_back({invalid, "invalid"});
            errors.push_back("Invalid symbol: " + invalid);
        }
    }


    file.close();


    // Display tokens
    cout << endl;
    cout << "LEXICAL ANALYZER" << endl;
    cout << "==============================" << endl;

    cout << left << setw(20) << "LEXEME"
         << "TOKEN" << endl;

    cout << "------------------------------" << endl;
    //setw(20) for formated output
    for (auto x : tokens)
    {
        cout << left << setw(20) << x.first
             << x.second << endl;
    }


    // Display lexical errors
    cout << endl;
    cout << "LEXICAL ERROR REPORT" << endl;
    cout << "==============================" << endl;

    if (errors.empty())
    {
        cout << "No lexical errors found." << endl;
    }
    else
    {
        for (string error : errors)
        {
            cout << error << endl;
        }
    }


    return 0;
}


// g++ Lexical_analyzer.cpp -o lexer
// ./lexer










































































// --------------------------------------------------------------------------


//lexical analyzer using lex fles tool:

%{
#include <stdio.h>
#include <string.h>


char symbol_table[100][50];
int symbol_count = 0;


void add_to_symbol_table(char* text) {
    for(int i = 0; i < symbol_count; i++) {
        if(strcmp(symbol_table[i], text) == 0) {
            return; 
        }
    }
    strcpy(symbol_table[symbol_count++], text);
}
%}


digit       [0-9]
letter      [a-zA-Z_]
id          {letter}({letter}|{digit})*
number      {digit}+
whitespace  [ \t\n\r]+

%%

"void"|"int"|"if"|"else"    { printf("KEYWORD      : %s\n", yytext); }
{number}                    { printf("NUMBER       : %s\n", yytext); }
{id}                        { printf("IDENTIFIER   : %s\n", yytext); add_to_symbol_table(yytext); }
">="|"="|"+"|"-"|"<="            { printf("OPERATOR     : %s\n", yytext); }

"("|")"|"{"|"}"|";"         { printf("PUNCTUATION  : %s\n", yytext); }
{whitespace}                { /* Ignore whitespaces */ }
.                           { printf("UNKNOWN      : %s\n", yytext); }

%%

int yywrap() {
    return 1; 
}

int main() {
    printf("--- Tokenized Output ---\n");
    yylex();

    printf("\n--- Symbol Table (Identifiers) ---\n");
    printf("Index\tSymbol\n");
    printf("--------------------------\n");
    for(int i = 0; i < symbol_count; i++) {
        printf("%d\t%s\n", i + 1, symbol_table[i]);
    }
    return 0;
}



// flex --version
// flex lexer.l
// gcc lex.yy.c -o lexer
// ./lexer < input.c 











































































// -------------------------------------------------------------------------
// operator precedence parser


#include <iostream>
#include <vector>
#include <string>

using namespace std;


// Return precedence of an operator
int precedence(char ch)
{
    if (ch == '+' || ch == '-')
        return 1;

    if (ch == '*' || ch == '/')
        return 2;

    return 0;
}


// Check whether character is an operator
bool isOperator(char ch)
{
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/';
}


// Get precedence relation
char getRelation(char stackTop, char input)
{
    // Parentheses
    if (stackTop == '(' && input == ')')
        return '=';

    if (stackTop == '(')
        return '<';

    if (input == '(')
        return '<';

    if (input == ')')
        return '>';


    // End marker
    if (stackTop == '$' && input == '$')
        return '=';

    if (stackTop == '$')
        return '<';

    if (input == '$')
        return '>';


    // id
    if (stackTop == 'i' && input == 'i')
        return ' ';

    if (stackTop == 'i')
        return '>';

    if (input == 'i')
        return '<';


    // Operators
    if (precedence(stackTop) < precedence(input))
        return '<';

    return '>';
}


// Convert stack into string
string stackString(vector<char> stack)
{
    string s;

    for (char ch : stack)
    {
        s += ch;
    }

    return s;
}


int main()
{
    string input;

    cout << "Enter expression using id: ";
    cin >> input;


    // Convert "id" into single symbol 'i'
    string converted = "";

    for (int i = 0; i < input.length(); i++)
    {
        if (input[i] == 'i' &&
            i + 1 < input.length() &&
            input[i + 1] == 'd')
        {
            converted += 'i';
            i++;
        }
        else
        {
            converted += input[i];
        }
    }

    // Add end marker
    converted += '$';


    // ---------------- PRECEDENCE TABLE ----------------

    cout << "\nOPERATOR PRECEDENCE TABLE\n";
    cout << "=========================\n";

    cout << "      id   +   -   *   /   (   )   $\n";

    cout << "id     -   >   >   >   >   -   >   >\n";
    cout << "+      <   >   >   <   <   <   >   >\n";
    cout << "-      <   >   >   <   <   <   >   >\n";
    cout << "*      <   >   >   >   >   <   >   >\n";
    cout << "/      <   >   >   >   >   <   >   >\n";
    cout << "(      <   <   <   <   <   <   =   -\n";
    cout << ")      -   >   >   >   >   -   >   >\n";
    cout << "$      <   <   <   <   <   <   -   =\n";


    // ---------------- PARSING ----------------

    vector<char> stack;

    // Initially put $ in stack
    stack.push_back('$');

    int i = 0;


    cout << "\nPARSING STEPS\n";
    cout << "============================================\n";
    cout << "STACK\t\tINPUT\t\tACTION\n";
    cout << "--------------------------------------------\n";


    while (true)
    {
        // Find top terminal of stack
        int j = stack.size() - 1;

        while (j >= 0 && stack[j] == 'E')
        {
            j--;
        }

        char top = stack[j];

        char current = converted[i];

        // Get precedence relation
        char relation = getRelation(top, current);


        // Display current step
        cout << stackString(stack)
             << "\t\t"
             << converted.substr(i)
             << "\t\t";


        // ---------------- ACCEPT ----------------

        if (top == '$' && current == '$')
        {
            cout << "ACCEPT\n";
            break;
        }


        // ---------------- SHIFT ----------------

        if (relation == '<' || relation == '=')
        {
            stack.push_back(current);
            i++;

            cout << "SHIFT\n";
        }


        // ---------------- REDUCE ----------------

        else if (relation == '>')
        {
            // id -> E
            if (stack.back() == 'i')
            {
                stack.pop_back();
                stack.push_back('E');

                cout << "REDUCE: id -> E\n";
            }

            // E op E -> E
            else if (stack.size() >= 3)
            {
                char op = stack[stack.size() - 2];

                if (isOperator(op))
                {
                    stack.pop_back();     // Remove E
                    stack.pop_back();     // Remove operator
                    stack.pop_back();     // Remove E

                    stack.push_back('E');

                    cout << "REDUCE: E "
                         << op
                         << " E -> E\n";
                }
                else
                {
                    cout << "REJECT\n";
                    break;
                }
            }
            else
            {
                cout << "REJECT\n";
                break;
            }
        }


        // ---------------- INVALID ----------------

        else
        {
            cout << "REJECT\n";
            break;
        }
    }


    return 0;
}

// g++ operator.cpp -o operator
// ./operator
// Input: i+i*i


















































































// -----------------------------------------------------------


// first and follow set calculator
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <sstream>
using namespace std;

/*
    Program to compute FIRST and FOLLOW sets of a CFG.

    Input format:
    - Enter number of productions.
    - Enter productions in the form:
          E->TR
          R->+TR|#
          T->FY
          Y->*FY|#
          F->(E)|i

    Here '#' represents epsilon (ε).

    Assumptions:
    - Non-terminals are uppercase letters (A-Z).
    - Terminals are lowercase letters or symbols such as +, *, (, ).
    - The first non-terminal on the left side is the start symbol.
*/

map<char, vector<string>> grammar;
map<char, set<char>> FIRST, FOLLOW;
set<char> nonTerminals;

// Check whether a symbol is a non-terminal
bool isNonTerminal(char c) {
    return c >= 'A' && c <= 'Z';
}

// Find FIRST of a string of grammar symbols
set<char> firstOfString(const string &str) {
    set<char> result;

    // Empty string
    if (str.empty()) {
        result.insert('#');
        return result;
    }

    bool allEpsilon = true;

    for (char symbol : str) {

        // Terminal
        if (!isNonTerminal(symbol)) {
            result.insert(symbol);
            allEpsilon = false;
            break;
        }

        // Non-terminal: add FIRST(symbol), except epsilon
        for (char x : FIRST[symbol]) {
            if (x != '#')
                result.insert(x);
        }

        // If this non-terminal cannot derive epsilon,
        // stop checking further symbols.
        if (FIRST[symbol].find('#') == FIRST[symbol].end()) {
            allEpsilon = false;
            break;
        }
    }

    // If every symbol can derive epsilon
    if (allEpsilon)
        result.insert('#');

    return result;
}

// Compute FIRST sets
void computeFIRST() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto &entry : grammar) {
            char lhs = entry.first;

            for (string rhs : entry.second) {

                set<char> temp = firstOfString(rhs);

                for (char x : temp) {
                    if (FIRST[lhs].insert(x).second)
                        changed = true;
                }
            }
        }
    }
}

// Compute FOLLOW sets
void computeFOLLOW(char startSymbol) {

    // '$' marks end of input
    FOLLOW[startSymbol].insert('$');

    bool changed = true;

    while (changed) {
        changed = false;

        for (auto &entry : grammar) {
            char lhs = entry.first;

            for (string rhs : entry.second) {

                for (int i = 0; i < (int)rhs.size(); i++) {

                    char current = rhs[i];

                    // FOLLOW is calculated only for non-terminals
                    if (!isNonTerminal(current))
                        continue;

                    // Remaining symbols after current non-terminal
                    string remaining = rhs.substr(i + 1);

                    // FIRST(remaining)
                    set<char> firstRemaining =
                        firstOfString(remaining);

                    // Add FIRST(remaining) - epsilon
                    for (char x : firstRemaining) {
                        if (x != '#') {
                            if (FOLLOW[current].insert(x).second)
                                changed = true;
                        }
                    }

                    /*
                        If remaining is empty OR
                        FIRST(remaining) contains epsilon,
                        then FOLLOW(LHS) is added to FOLLOW(current).
                    */
                    if (remaining.empty() ||
                        firstRemaining.find('#') != firstRemaining.end()) {

                        for (char x : FOLLOW[lhs]) {
                            if (FOLLOW[current].insert(x).second)
                                changed = true;
                        }
                    }
                }
            }
        }
    }
}

// Display a set
void displaySet(const set<char> &s) {
    cout << "{ ";

    for (char c : s) {
        if (c == '#')
            cout << "ε ";
        else
            cout << c << " ";
    }

    cout << "}";
}

int main() {

    int n;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "\nEnter productions (use # for epsilon):\n";

    string production;
    char startSymbol = '\0';

    for (int i = 0; i < n; i++) {

        cin >> production;

        // Example: E->TR|#
        char lhs = production[0];

        if (i == 0)
            startSymbol = lhs;

        nonTerminals.insert(lhs);

        // Find ->
        size_t arrow = production.find("->");

        if (arrow == string::npos) {
            cout << "Invalid production: " << production << endl;
            return 0;
        }

        // Get RHS
        string rhs = production.substr(arrow + 2);

        // Split alternatives using |
        stringstream ss(rhs);
        string alternative;

        size_t start = 0;

        while (start < rhs.length()) {

            size_t pos = rhs.find('|', start);

            if (pos == string::npos)
                pos = rhs.length();

            alternative = rhs.substr(start, pos - start);

            if (alternative.empty())
                alternative = "#";

            grammar[lhs].push_back(alternative);

            start = pos + 1;
        }
    }

    // Initialize FIRST and FOLLOW for all non-terminals
    for (char nt : nonTerminals) {
        FIRST[nt];
        FOLLOW[nt];
    }

    // Compute FIRST
    computeFIRST();

    // Compute FOLLOW
    computeFOLLOW(startSymbol);

    // Display FIRST sets
    cout << "\n========== FIRST SETS ==========\n";

    for (char nt : nonTerminals) {
        cout << "FIRST(" << nt << ") = ";
        displaySet(FIRST[nt]);
        cout << endl;
    }

    // Display FOLLOW sets
    cout << "\n========== FOLLOW SETS ==========\n";

    for (char nt : nonTerminals) {
        cout << "FOLLOW(" << nt << ") = ";
        displaySet(FOLLOW[nt]);
        cout << endl;
    }

    cout << "\nFIRST and FOLLOW sets generated successfully.\n";

    return 0;
}



// g++ first_follow.cpp -o first_follow
// ./first_follow
// Input:
// 5
// E->TR
// R->+TR|#
// T->FY
// Y->*FY|#
// F->(E)|i






















// -----------------------------------------------------------