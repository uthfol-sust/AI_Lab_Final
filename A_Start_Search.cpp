#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <set>
#include <algorithm>
using namespace std;

unordered_map<string, vector<pair<string, double>>> graph = {
    {"A", {{"B", 1}, {"C", 4}}},
    {"B", {{"A", 1}, {"C", 2}, {"D", 5}}},
    {"C", {{"A", 4}, {"B", 2}, {"D", 1}}},
    {"D", {{"B", 5}, {"C", 1}}}
};

unordered_map<string, double> heuristic = {
    {"A", 7},
    {"B", 6}, 
    {"C", 2}, 
    {"D", 0}
};

vector<string> reconstruct_path(unordered_map<string, string>& came_from, string current) {
    vector<string> path;
    while (!current.empty()) {
        path.push_back(current);
        current = came_from[current];
    }
    reverse(path.begin(), path.end());
    return path;
}

void a_star_search(const string& start, const string& goal) {
    
    typedef pair<double, string> PQElement;
    priority_queue<PQElement, vector<PQElement>, greater<PQElement>> open_set;
    unordered_map<string, double> g_score; 
    unordered_map<string, string> came_from; 
    set<string> closed_set;

    g_score[start] = 0;
    open_set.push({heuristic[start], start});
    came_from[start] = "";

    while (!open_set.empty()) {

        string current = open_set.top().second;
        open_set.pop();

        if (current == goal) {
            vector<string> path = reconstruct_path(came_from, goal);
            cout << "Path: ";
            for (const string& n : path) cout << n << " ";
            cout << "\nTotal cost: " << g_score[goal] << endl;
            return;
        }

        closed_set.insert(current);

        for (const auto& neighbor : graph[current]) {
            string neighbor_name = neighbor.first;
            double cost = neighbor.second;
            double tentative_g = g_score[current] + cost;

            if (closed_set.count(neighbor_name)) continue;

            if (!g_score.count(neighbor_name) || tentative_g < g_score[neighbor_name]) {
                g_score[neighbor_name] = tentative_g;
                came_from[neighbor_name] = current;
                double f = tentative_g + heuristic[neighbor_name];
                open_set.push({f, neighbor_name});
            }
        }
    }
    cout << "No path found." << endl;
}

int main() {
    string start, goal;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter goal node: ";
    cin >> goal;
    a_star_search(start, goal);
}
