#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
using namespace std;


vector<string> variables; // List of regions
map<string, vector<string>> domains; 
map<string, vector<string>> neighbors; 
map<string, string> assignment; 

bool is_consistent(const string& var, const string& value) {
    for (const string& neighbor : neighbors[var]) {
        if (assignment.count(neighbor) && assignment[neighbor] == value) {
            return false;
        }
    }
    return true;
}

bool backtrack() {
    if (assignment.size() == variables.size())
        return true;

    string unassigned_region = "";
    for (const string& region : variables) {
        if (assignment.find(region) == assignment.end()) {
            unassigned_region = region;
            break;
        }
    }

    for (const string& color : domains[unassigned_region]) {
        if (is_consistent(unassigned_region, color)) {
            assignment[unassigned_region] = color; 

            bool result = backtrack();
            if (result) {
                return true; 
            }

            
            assignment.erase(unassigned_region);
        }
    }
    return false;
}

void print_assignment() {
    for (const auto& p : assignment) {
        cout << p.first << ": " << p.second << endl;
    }
}

int main() {
    variables = {"WA", "NT", "SA", "Q", "NSW", "V", "T"};

    vector<string> colors = {"red", "green", "blue"};

    for (const string& var : variables) {
        domains[var] = colors;
    }

    neighbors = {
        {"WA", {"NT", "SA"}},
        {"NT", {"WA", "SA", "Q"}},
        {"SA", {"WA", "NT", "Q", "NSW", "V"}},
        {"Q", {"NT", "SA", "NSW"}},
        {"NSW", {"SA", "Q", "V"}},
        {"V", {"SA", "NSW"}},
        {"T", {}}
    };

    if (backtrack()) {
        cout << "Solution found:\n";
        print_assignment();
    } else {
        cout << "No solution found." << endl;
    }
}
