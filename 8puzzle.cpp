#include <bits/stdc++.h>
using namespace std;

struct Node {
    string state;   // puzzle state as a string
    int g;          // cost so far (depth)
    int h;          // heuristic cost
    int f;          // total = g + h
    string parent;  // for path reconstruction
};

// goal configuration
string goal = "123804765";

// directions: up, down, left, right
int row[] = {-1, 1, 0, 0};
int col[] = {0, 0, -1, 1};

// check if position is valid
bool isValid(int r, int c) {
    return r >= 0 && r < 3 && c >= 0 && c < 3;
}

// Manhattan distance heuristic
int manhattan(string s) {
    int dist = 0;
    for (int i = 0; i < 9; i++) {
        if (s[i] == '0') continue;
        int val = s[i] - '1';
        int goalR = val / 3, goalC = val % 3;
        int curR = i / 3, curC = i % 3;
        dist += abs(goalR - curR) + abs(goalC - curC);
    }
    return dist;
}

// print board from string
void printState(string s) {
    cout << "-----------\n";
    for (int i = 0; i < 9; i++) {
        if (s[i] == '0') cout << " _ ";
        else cout << " " << s[i] << " ";
        if (i % 3 == 2) cout << "\n";
    }
    cout << "-----------\n";
}

void solvePuzzle(string start) {
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;
    unordered_map<string, Node> all; // store node info
    unordered_set<string> closed;

    Node startNode = {start, 0, manhattan(start), manhattan(start), ""};
    pq.push({startNode.f, start});
    all[start] = startNode;

    while (!pq.empty()) {
        auto [f, state] = pq.top();
        pq.pop();

        Node curr = all[state];
        closed.insert(state);

        if (state == goal) {
            cout << "\n✅ Solution found with cost: " << curr.g << "\n";

            // reconstruct path
            vector<string> path;
            while (state != "") {
                path.push_back(state);
                state = all[state].parent;
            }
            reverse(path.begin(), path.end());

            cout << "\nMoves to reach goal:\n";
            for (auto &s : path) printState(s);
            return;
        }

        int zero = state.find('0');
        int r = zero / 3, c = zero % 3;

        for (int i = 0; i < 4; i++) {
            int newR = r + row[i], newC = c + col[i];
            if (!isValid(newR, newC)) continue;

            string newState = state;
            swap(newState[r * 3 + c], newState[newR * 3 + newC]);

            if (closed.count(newState)) continue;

            int gNew = curr.g + 1;
            int hNew = manhattan(newState);
            int fNew = gNew + hNew;

            if (!all.count(newState) || fNew < all[newState].f) {
                all[newState] = {newState, gNew, hNew, fNew, state};
                pq.push({fNew, newState});
            }
        }
    }

    cout << "\n❌ No solution exists.\n";
}

int main() {
    cout << "Enter initial 3x3 puzzle state (use 0 for blank):\n";
    string start = "";
    for (int i = 0; i < 9; i++) {
        char x;
        cin >> x;
        start += x;
    }

    cout << "\nStarting A* search...\n";
    solvePuzzle(start);

    return 0;
}
