#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <cctype>

using namespace std;

int n;
vector<string> productions;
map<char, set<char>> First;
map<char, set<char>> Follow;

// Function to compute FIRST set
void computeFirst(char c) {
    // If it's a terminal or epsilon (#), its FIRST set is just itself
    if (!isupper(c)) {
        First[c].insert(c);
        return;
    }

    // If it's a non-terminal, look at all its productions
    for (int i = 0; i < n; i++) {
        if (productions[i][0] == c) {
            // Check the right side of the production (starts at index 2 because of 'A=')
            string rhs = productions[i].substr(2);
            bool all_have_epsilon = true;

            for (size_t j = 0; j < rhs.length(); j++) {
                char next_sym = rhs[j];
                computeFirst(next_sym); // Recursive call

                // Add everything from FIRST(next_sym) to FIRST(c) except epsilon '#'
                bool has_epsilon = false;
                for (char sym : First[next_sym]) {
                    if (sym == '#') {
                        has_epsilon = true;
                    } else {
                        First[c].insert(sym);
                    }
                }

                // If this symbol doesn't derive epsilon, we stop checking the rest of the string
                if (!has_epsilon) {
                    all_have_epsilon = false;
                    break; 
                }
            }
            // If every single symbol in the right side derived epsilon, add epsilon to FIRST(c)
            if (all_have_epsilon) {
                First[c].insert('#');
            }
        }
    }
}

// Function to compute FOLLOW set
void computeFollow(char c) {
    // The start symbol always gets the end marker '$'
    if (c == productions[0][0]) {
        Follow[c].insert('$');
    }

    // Look for 'c' on the right side of ALL productions
    for (int i = 0; i < n; i++) {
        string rhs = productions[i].substr(2);
        char lhs = productions[i][0];

        for (size_t j = 0; j < rhs.length(); j++) {
            if (rhs[j] == c) {
                bool next_is_epsilon = true;

                // Check the symbols following 'c'
                for (size_t k = j + 1; k < rhs.length(); k++) {
                    char next_sym = rhs[k];
                    bool has_epsilon = false;

                    // Add FIRST(next_sym) to FOLLOW(c) except epsilon
                    for (char sym : First[next_sym]) {
                        if (sym == '#') {
                            has_epsilon = true;
                        } else {
                            Follow[c].insert(sym);
                        }
                    }

                    if (!has_epsilon) {
                        next_is_epsilon = false;
                        break;
                    }
                }

                // If 'c' is at the very end, or everything after it derives epsilon, 
                // add FOLLOW(Left Hand Side) to FOLLOW(c)
                if (next_is_epsilon && lhs != c) {
                    computeFollow(lhs); // Recursive call
                    for (char sym : Follow[lhs]) {
                        Follow[c].insert(sym);
                    }
                }
            }
        }
    }
}

int main() {
    cout << "Enter number of productions:\n";
    cin >> n;

    cout << "Enter the productions (e.g., E=TR):\n";
    for (int i = 0; i < n; i++) {
        string prod;
        cin >> prod;
        productions.push_back(prod);
    }

    // 1. Compute FIRST sets for all non-terminals
    for (int i = 0; i < n; i++) {
        computeFirst(productions[i][0]);
    }

    // 2. Compute FOLLOW sets for all non-terminals
    for (int i = 0; i < n; i++) {
        computeFollow(productions[i][0]);
    }

    // 3. Print the Output exactly as requested by the manual
    cout << "\n--- Output ---\n";
    
    // Print FIRST
    set<char> printedFirst;
    for (int i = 0; i < n; i++) {
        char nt = productions[i][0];
        if (printedFirst.find(nt) == printedFirst.end()) {
            cout << "FIRST(" << nt << ") = { ";
            for (char sym : First[nt]) cout << sym << " ";
            cout << "}\n";
            printedFirst.insert(nt);
        }
    }

    // Print FOLLOW
    set<char> printedFollow;
    for (int i = 0; i < n; i++) {
        char nt = productions[i][0];
        if (printedFollow.find(nt) == printedFollow.end()) {
            cout << "FOLLOW(" << nt << ") = { ";
            for (char sym : Follow[nt]) cout << sym << " ";
            cout << "}\n";
            printedFollow.insert(nt);
        }
    }

    return 0;
}
