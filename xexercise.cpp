// #include <bits/stdc++.h>
// using namespace std;

// vector<int> adj[3000];
// vector<bool> visited(3000, false);
// vector<int> parent(3000, -1);
// vector<int> path;
// bool found = false;

// void DFS(int node, int end , int limit) {
//     if (found) return;
//     visited[node] = true;
//     path.push_back(node);

//     if (node == end) {
//         found = true;
//         return;
//     }

//     if(limit<1){
//       return;
//     }

//     for (auto neighbor : adj[node]) {
//         if (!visited[neighbor]) {
//             parent[neighbor] = node;
//             DFS(neighbor, end,limit-1);
//         }
//     }
// }

// int main() {

//     int n, m;
//     cout << "Enter number of Nodes and Edges: ";
//     cin >> n >> m;

//     for (int i = 0; i < m; i++) {
//         int u, v;
//         cin >> u >> v;
//         adj[u].push_back(v);
//         adj[v].push_back(u);
//     }

//     int start, end;
//     cout << "Enter Start and End Node: ";
//     cin >> start >> end;

//     DFS(start, end,2);

//     if (!found) {
//         cout << "No path found between " << start << " and " << end << "\n";
//         return 0;
//     }

//     vector<int> vc;
//     while (end != -1) {
//         vc.push_back(end);
//         end = parent[end];
//     }
//     reverse(vc.begin(), vc.end());

//     cout << "Visited Nodes: ";
//     for (int node : path) cout << node << " ";
//     cout << "\nPath: ";
//     for (int node : vc) cout << node << " ";
//     cout << "\n";
// }



//IDS

#include <bits/stdc++.h>
using namespace std;

vector<int> adj[3000];
vector<int> path;
bool found = false;

void dls(int node, int end, int depth, int limit) {
    if (found) return;
    path.push_back(node);

    if (node == end) {
        found = true;
        return;
    }

    if (depth >= limit) {
        path.pop_back();
        return;
    }

    for (auto neighbor : adj[node]) {
        dls(neighbor, end, depth + 1, limit);
        if (found) return;
    }

    path.pop_back(); 
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (auto &it : adj)
        sort(it.begin(), it.end());

    int start, dest, max_limit;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter destination node: ";
    cin >> dest;
    cout << "Enter maximum depth limit to search: ";
    cin >> max_limit;

    for (int i = 0; i <= max_limit; i++) {
        path.clear();
        found = false;
        dls(start, dest, 0, i);

        if (found) {
            cout << "\nGoal found at depth limit: " << i << "\n";
            cout << "Path: ";
            for (auto node : path) cout << node << " ";
            cout << "\n";
            return 0;
        }
    }

    cout << "\nGoal not found up to depth limit " << max_limit << "\n";
}
