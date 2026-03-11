#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string input;
    cout << "Enter the production (e.g., S->S+S|S*S|a): ";
    getline(cin, input); // Using getline to safely read the whole line

    // 1. Sanitize Input: Remove all spaces so we don't get parsing errors
    input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());

    // 2. Locate the "->"
    size_t arrow_pos = input.find("->");
    if (arrow_pos == string::npos) {
        cout << "Error: Invalid format!" << endl;
        return 1;
    }

    // 3. Extract the Non-Terminal (Left Side)
    string nt = input.substr(0, arrow_pos);
    string right_side = input.substr(arrow_pos + 2);

    vector<string> alphas; // Stores the left-recursive parts
    vector<string> betas;  // Stores the base cases

    // 4. Split the right side by the '|' character
    size_t pos = 0;
    string token;
    while ((pos = right_side.find('|')) != string::npos) {
        token = right_side.substr(0, pos);
        
        // Check if the piece starts with our Non-Terminal
        if (token.substr(0, nt.length()) == nt) {
            alphas.push_back(token.substr(nt.length())); // Chop off the NT and save the rest
        } else {
            betas.push_back(token);
        }
        right_side.erase(0, pos + 1); // Move to the next piece
    }
    
    // Check the final piece after the last '|'
    token = right_side;
    if (token.substr(0, nt.length()) == nt) {
        alphas.push_back(token.substr(nt.length()));
    } else {
        betas.push_back(token);
    }

    // 5. Apply the Formula and Print
    if (alphas.empty()) {
        cout << "\nGrammar is NOT Left Recursive." << endl;
        cout << "Original: " << input << endl;
    } else {
        if (betas.empty()) {
            cout << "\nError: Grammar is Left Recursive but has no base cases (betas) to terminate!" << endl;
            return 1;
        }

        cout << "\nGrammar IS Left Recursive." << endl;
        cout << "Eliminated Grammar:" << endl;
        
        // Print Rule 1: A -> B1A' | B2A' | ...
        cout << nt << " -> ";
        for (size_t i = 0; i < betas.size(); ++i) {
            // If the base case is epsilon (often typed as 'e' or 'E'), it just becomes A'
            if (betas[i] == "e" || betas[i] == "E" || betas[i] == "ε") {
                cout << nt << "'"; 
            } else {
                cout << betas[i] << nt << "'";
            }
            if (i != betas.size() - 1) cout << " | "; // Add pipe between items
        }
        cout << endl;

        // Print Rule 2: A' -> a1A' | a2A' | ... | e
        cout << nt << "' -> ";
        for (size_t i = 0; i < alphas.size(); ++i) {
            cout << alphas[i] << nt << "' | ";
        }
        cout << "e" << endl; // Always ends with epsilon
    }

    return 0;
}
