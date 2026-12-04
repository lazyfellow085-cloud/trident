#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> FIRST, FOLLOW;
set<char> nonTerminals;

bool isNonTerminal(char c) {
    return c >= 'A' && c <= 'Z';
}

void findFirst(char symbol) {

    if (!isNonTerminal(symbol)) {
        FIRST[symbol].insert(symbol);
        return;
    }

    for (string rhs : grammar[symbol]) {

        bool allEpsilon = true;

        for (char x : rhs) {

            if (x == '#') {
                FIRST[symbol].insert('#');
                break;
            }

            if (!isNonTerminal(x)) {
                FIRST[symbol].insert(x);
                allEpsilon = false;
                break;
            }

            findFirst(x);

            for (char c : FIRST[x]) {
                if (c != '#')
                    FIRST[symbol].insert(c);
            }

            if (FIRST[x].count('#') == 0) {
                allEpsilon = false;
                break;
            }
        }

        if (allEpsilon)
            FIRST[symbol].insert('#');
    }
}

void findFollow(char symbol) {

    for (auto p : grammar) {

        char lhs = p.first;

        for (string rhs : p.second) {

            for (int i = 0; i < rhs.length(); i++) {

                if (rhs[i] != symbol)
                    continue;

                bool addFollow = true;

                for (int j = i + 1; j < rhs.length(); j++) {

                    char x = rhs[j];

                    if (!isNonTerminal(x)) {

                        if (x != '#')
                            FOLLOW[symbol].insert(x);

                        addFollow = false;
                        break;
                    }

                    for (char c : FIRST[x]) {
                        if (c != '#')
                            FOLLOW[symbol].insert(c);
                    }

                    if (FIRST[x].count('#') == 0) {
                        addFollow = false;
                        break;
                    }
                }

                if (addFollow && lhs != symbol) {

                    for (char c : FOLLOW[lhs])
                        FOLLOW[symbol].insert(c);
                }
            }
        }
    }
}

int main() {

    int n;
    char start;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "Enter productions (use # for epsilon):\n";

    for (int i = 0; i < n; i++) {

        string p;
        cin >> p;

        char lhs = p[0];

        // First production's LHS is the start symbol
        if (i == 0)
            start = lhs;

        nonTerminals.insert(lhs);

        string rhs = "";

        for (int j = 3; j <= p.length(); j++) {

            if (j == p.length() || p[j] == '|') {

                grammar[lhs].push_back(rhs);
                rhs = "";
            }
            else {
                rhs += p[j];
            }
        }
    }

    // Compute FIRST
    for (char nt : nonTerminals)
        findFirst(nt);

    // $ belongs to FOLLOW of start symbol
    FOLLOW[start].insert('$');

    // Compute FOLLOW until no changes
    bool changed = true;

    while (changed) {

        changed = false;

        map<char, set<char>> old = FOLLOW;

        for (char nt : nonTerminals)
            findFollow(nt);

        if (old != FOLLOW)
            changed = true;
    }

    cout << "\nFIRST sets:\n";

    for (char nt : nonTerminals) {

        cout << "FIRST(" << nt << ") = { ";

        for (char c : FIRST[nt])
            cout << c << " ";

        cout << "}\n";
    }

    cout << "\nFOLLOW sets:\n";

    for (char nt : nonTerminals) {

        cout << "FOLLOW(" << nt << ") = { ";

        for (char c : FOLLOW[nt])
            cout << c << " ";

        cout << "}\n";
    }

    return 0;
}