#include <bits/stdc++.h>
using namespace std;

vector<int> adj_list[30000];
vector<int> parent(30000, -1);
vector<int> visited(30000, 0);
vector<int> path;
bool found = false;

void DLS(int node, int dest, int depthLimit) {
    visited[node] = 1;
    path.push_back(node);

    if (node == dest) {
        found = true;
        return;
    }

    if (depthLimit <= 0) return;

    for (int neighbor : adj_list[node]) {
        if (!visited[neighbor]) {
            parent[neighbor] = node;
            DLS(neighbor, dest, depthLimit - 1);
            if (found) return;
        }
    }
}

int main() 
{
    int m = 23;
    while (m--) {
        char x, y;
        cin >> x >> y;
        int a = x - 'A';
        int b = y - 'A';
        adj_list[a].push_back(b);
        adj_list[b].push_back(a);
    }

    int start = 0; 
    int dest = 14; 
    int limit = 4; 

    fill(visited.begin(), visited.end(), 0);
    DLS(start, dest, limit);

    
    vector<char> vc;
    while (dest != -1) {
        vc.push_back('A' + dest);
        dest = parent[dest];
    }
    reverse(vc.begin(), vc.end());

    cout << "Path from A to O (via DLS depth " << limit << "):\n";
    for (char c : vc) cout << c << " ";
    cout << "\n";   
   

    cout << "Visited nodes in DLS order:\n";
    for (int it : path) cout << (char)('A' + it) << " ";
    cout << "\n";
}
