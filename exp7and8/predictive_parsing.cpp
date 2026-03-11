#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <cctype>
#include <iomanip>

using namespace std;

int n;
vector<string> productions;
map<char, set<char>> First;
map<char, set<char>> Follow;
set<char> terminals;
set<char> non_terminals;
map<pair<char, char>, string> parsingTable; // M[A, a]

// Function to compute FIRST set for a single character
void computeFirst(char c) {
    if (!isupper(c)) {
        First[c].insert(c);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (productions[i][0] == c) {
            string rhs = productions[i].substr(2);
            bool all_have_epsilon = true;
            for (size_t j = 0; j < rhs.length(); j++) {
                char next_sym = rhs[j];
                computeFirst(next_sym);
                bool has_epsilon = false;
                for (char sym : First[next_sym]) {
                    if (sym == '#') has_epsilon = true;
                    else First[c].insert(sym);
                }
                if (!has_epsilon) {
                    all_have_epsilon = false;
                    break;
                }
            }
            if (all_have_epsilon) First[c].insert('#');
        }
    }
}

// Function to compute FOLLOW set
void computeFollow(char c) {
    if (c == productions[0][0]) Follow[c].insert('$');
    for (int i = 0; i < n; i++) {
        string rhs = productions[i].substr(2);
        char lhs = productions[i][0];
        for (size_t j = 0; j < rhs.length(); j++) {
            if (rhs[j] == c) {
                bool next_is_epsilon = true;
                for (size_t k = j + 1; k < rhs.length(); k++) {
                    char next_sym = rhs[k];
                    bool has_epsilon = false;
                    for (char sym : First[next_sym]) {
                        if (sym == '#') has_epsilon = true;
                        else Follow[c].insert(sym);
                    }
                    if (!has_epsilon) {
                        next_is_epsilon = false;
                        break;
                    }
                }
                if (next_is_epsilon && lhs != c) {
                    computeFollow(lhs);
                    for (char sym : Follow[lhs]) Follow[c].insert(sym);
                }
            }
        }
    }
}

// Function to compute FIRST set of a full string (RHS of a production)
set<char> getFirstOfString(string s) {
    set<char> result;
    bool all_have_epsilon = true;
    for (char c : s) {
        bool has_epsilon = false;
        for (char sym : First[c]) {
            if (sym == '#') has_epsilon = true;
            else result.insert(sym);
        }
        if (!has_epsilon) {
            all_have_epsilon = false;
            break;
        }
    }
    if (all_have_epsilon) result.insert('#');
    return result;
}

int main() {
    cout << "Enter number of productions:\n";
    cin >> n;
    cout << "Enter productions (Use X for E', Y for T', # for epsilon):\n";
    
    for (int i = 0; i < n; i++) {
        string prod;
        cin >> prod;
        productions.push_back(prod);
        non_terminals.insert(prod[0]);
        for (size_t j = 2; j < prod.length(); j++) {
            if (!isupper(prod[j]) && prod[j] != '#') {
                terminals.insert(prod[j]);
            }
        }
    }
    terminals.insert('$'); // Add end marker

    // 1. Compute FIRST and FOLLOW
    for (char nt : non_terminals) computeFirst(nt);
    for (char nt : non_terminals) computeFollow(nt);

    // 2. Construct the Parsing Table
    for (string prod : productions) {
        char lhs = prod[0];
        string rhs = prod.substr(2);
        
        // Find FIRST of the entire right-hand side
        set<char> first_rhs = getFirstOfString(rhs);
        
        // Rule 1: For each terminal 'a' in FIRST(alpha), add A -> alpha to M[A, a]
        for (char a : first_rhs) {
            if (a != '#') {
                parsingTable[{lhs, a}] = prod;
            }
        }
        
        // Rule 2 & 3: If epsilon is in FIRST(alpha), for each 'b' in FOLLOW(A), add to M[A, b]
        if (first_rhs.count('#')) {
            for (char b : Follow[lhs]) {
                parsingTable[{lhs, b}] = prod;
            }
        }
    }

    // 3. Print the Parsing Table
    cout << "\n--- PREDICTIVE PARSING TABLE ---\n";
    cout << setw(10) << "NT";
    for (char t : terminals) cout << setw(15) << t;
    cout << "\n--------------------------------------------------------------------------------\n";
    
    for (char nt : non_terminals) {
        cout << setw(10) << nt;
        for (char t : terminals) {
            if (parsingTable.count({nt, t})) {
                cout << setw(15) << parsingTable[{nt, t}];
            } else {
                cout << setw(15) << "-"; // Empty entry
            }
        }
        cout << "\n";
    }

    return 0;
}

// 8
// E=TX
// X=+TX
// X=#
// T=FY
// Y=*FY
// Y=#
// F=(E)
// F=i
