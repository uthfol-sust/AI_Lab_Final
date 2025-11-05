#include <bits/stdc++.h>
using namespace std;

vector<int> adj_list[30000];

void BFS(int node) {
    vector<bool> visited(30000, false); 
    queue<int> qu;
    vector<int> vis;
    vector<int> parent(30000, -1);
    
    qu.push(node);
    visited[node] = true;

    while (!qu.empty()) {
        int cur = qu.front();
        vis.push_back(cur);
        qu.pop();

        for (int i : adj_list[cur]) {
            if (!visited[i]) {
                qu.push(i);
                visited[i] = true;
                parent[i] = cur;
            }
        }
    }

   int dest = 14; 

   vector<char>vc;
   while (dest != -1) 
   {
      vc.push_back('A' + dest);
      dest = parent[dest];
   }
   reverse(vc.begin(), vc.end());

   cout << "Shortest path from A to O:\n";
   for (char c : vc) 
   cout << c << " ";
   cout << "\n\n";
    

    cout << "Visited nodes in BFS order:\n";
    for (auto it : vis) 
    {
      cout << (char)('A' + it) << " ";
    }
    cout << endl;
}

int main() {
    int n =15;
    int m = 14;
    while (m--) {
        char x, y;
        cin >> x >> y;

        int a = x - 'A';
        int b = y - 'A';
        adj_list[a].push_back(b);
        adj_list[b].push_back(a);
    }

    int start = 0;
    BFS(start);
}
