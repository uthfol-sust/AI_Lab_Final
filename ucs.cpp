#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 1e9;
typedef pair<int, int> Edge; 

int main() {
    int n, e;
    cout << "Enter number of nodes: ";
    cin >> n;
    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<Edge>> graph(n);

    cout << "Enter edges (u v w):" << endl;
    for (int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back(make_pair(v, w));
        // If graph is undirected, also add the reverse edge:
        // graph[v].push_back(make_pair(u, w));
    }

    int start, goal;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter goal node: ";
    cin >> goal;

    vector<int> dist(n, INF);
    vector<int> prev(n, -1);

    // Min-heap (cost, node)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[start] = 0;
    pq.push(make_pair(0, start));

    while (!pq.empty()) {
        pair<int,int> current = pq.top();
        pq.pop();
        int cost = current.first;
        int u = current.second;

        if (cost > dist[u]) continue;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    if (dist[goal] == INF) {
        cout << "No path found from " << start << " to " << goal << ".\n";
    } else {
        cout << "Least cost from " << start << " to " << goal << " = " << dist[goal] << endl;

        // Reconstruct path
        vector<int> path;
        for (int cur = goal; cur != -1; cur = prev[cur])
            path.push_back(cur);
        reverse(path.begin(), path.end());

        cout << "Path: ";
        for (size_t i = 0; i < path.size(); i++) {
            if (i) cout << " -> ";
            cout << path[i];
        }
        cout << endl;
    }

    return 0;
}
