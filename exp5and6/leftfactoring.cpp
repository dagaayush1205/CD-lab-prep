#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string input;
    cout << "Enter the production (e.g., S->iEtS|iEtSeS|a): ";
    getline(cin, input);

    // 1. Sanitize: Remove spaces
    input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());

    size_t arrow_pos = input.find("->");
    if (arrow_pos == string::npos) {
        cout << "Error: Invalid format!" << endl;
        return 1;
    }

    // 2. Extract Non-Terminal and Right Hand Side
    string nt = input.substr(0, arrow_pos);
    string rhs = input.substr(arrow_pos + 2);

    // 3. Split the right side by '|'
    vector<string> alts;
    size_t pos = 0;
    while ((pos = rhs.find('|')) != string::npos) {
        alts.push_back(rhs.substr(0, pos));
        rhs.erase(0, pos + 1);
    }
    alts.push_back(rhs);

    // 4. Find the Longest Common Prefix (alpha) between the first two alternatives
    string alpha = "";
    if (alts.size() > 1) {
        string first = alts[0];
        string second = alts[1];
        int i = 0;
        // Compare character by character until they stop matching
        while (i < first.length() && i < second.length() && first[i] == second[i]) {
            alpha += first[i];
            i++;
        }
    }

    if (alpha == "") {
        cout << "\nNo Left Factoring required (No common prefix found)." << endl;
        return 0;
    }

    // 5. Separate into Factored (has the prefix) and Unfactored (doesn't have it)
    vector<string> betas;
    vector<string> unfactored;

    for (size_t i = 0; i < alts.size(); i++) {
        // If the alternative starts with our common prefix
        if (alts[i].substr(0, alpha.length()) == alpha) {
            string beta = alts[i].substr(alpha.length()); // Extract everything AFTER the prefix
            if (beta == "") beta = "e"; // If nothing is left, it becomes epsilon
            betas.push_back(beta);
        } else {
            unfactored.push_back(alts[i]);
        }
    }

    // 6. Print the output according to the formula
    cout << "\nGrammar requires Left Factoring." << endl;
    cout << "Eliminated Grammar:" << endl;
    
    // Print A -> alpha A' | unfactored
    cout << nt << " -> " << alpha << nt << "'";
    for (size_t i = 0; i < unfactored.size(); i++) {
        cout << " | " << unfactored[i];
    }
    cout << endl;

    // Print A' -> beta1 | beta2
    cout << nt << "' -> ";
    for (size_t i = 0; i < betas.size(); i++) {
        cout << betas[i];
        if (i != betas.size() - 1) cout << " | ";
    }
    cout << endl;

    return 0;
}
