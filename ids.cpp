#include <bits/stdc++.h>
using namespace std;

map<char, vector<char>> adj;
vector<char> path;
bool found = false;

void dls(char node, char dest, int depth, int limit) {
    if (found) return;
    path.push_back(node);

    if (node == dest) {
        found = true;
        return;
    }

    if (depth >= limit) {
        path.pop_back();
        return;
    }

    for (char neighbor : adj[node]) {
        dls(neighbor, dest, depth+1, limit);
        if (found) return;
    }

    path.pop_back(); 
}

bool ids(char start, char dest, int max_limit) {
    for (int limit = 0; limit <= max_limit; ++limit) {
        path.clear();
        found = false;
        dls(start, dest, 0, limit);
        if (found) {
            cout << "Found at depth limit " << limit << endl;
            return true;
        }
    }
    return false;
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter " << n-1 << " edges (e.g., A B):" << endl;
    for (int i = 0; i < n-1; ++i) {
        char u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (auto &p : adj)
        sort(p.second.begin(), p.second.end());

    char start, dest;
    int max_limit;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter destination node: ";
    cin >> dest;
    cout << "Enter maximum depth limit to search: ";
    cin >> max_limit;

    bool success = ids(start, dest, max_limit);

    if (success) {
        cout << "Path from " << start << " to " << dest << ": ";
        for (char c : path) cout << c << " ";
        cout << endl;
    } else {
        cout << "Failure: goal not found up to depth limit " << max_limit << endl;
    }

    return 0;
}