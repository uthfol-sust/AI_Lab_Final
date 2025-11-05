#include <bits/stdc++.h>
using namespace std;

// Function to print the color assignment
void printSolution(vector<int>& color) {
    cout << "\nSolution Exists: Following are the assigned colors:\n";
    for (int i = 0; i < color.size(); i++)
        cout << "Vertex " << i << " ---> Color " << color[i] << "\n";
}

// Check if it's safe to color vertex v with color c
bool isSafe(int v, vector<vector<int>>& adj, vector<int>& color, int c) {
    for (int neighbor : adj[v]) {
        if (color[neighbor] == c)
            return false;
    }
    return true;
}

// Recursive utility function for M-Coloring
bool graphColoringUtil(vector<vector<int>>& adj, int m, vector<int>& color, int v) {
    int V = adj.size();
    if (v == V)
        return true; // all vertices colored

    // Try assigning each color (1..m)
    for (int c = 1; c <= m; c++) {
        if (isSafe(v, adj, color, c)) {
            color[v] = c; // assign color

            if (graphColoringUtil(adj, m, color, v + 1))
                return true;

            color[v] = 0; // backtrack
        }
    }

    return false;
}

// Main function to solve the M-coloring problem
bool graphColoring(vector<vector<int>>& adj, int m) {
    int V = adj.size();
    vector<int> color(V, 0);

    if (!graphColoringUtil(adj, m, color, 0)) {
        cout << "\nSolution does not exist\n";
        return false;
    }

    printSolution(color);
    return true;
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<int>> adj(V);

    cout << "Enter " << E << " edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); // undirected graph
    }

    int m;
    cout << "Enter number of colors: ";
    cin >> m;

    graphColoring(adj, m);

    return 0;
}
