#include <bits/stdc++.h>
using namespace std;

vector<int>adj_list[30000];
vector<int>visited(30000, 0);
vector<int>parent(30000, -1);
vector<int>path;
bool found=false;

void DFS(int node, int dest) {
    visited[node] = 1;
    path.push_back(node); 

    if (node == dest) {
        found = true;
        return;
    }

    for (int neighbor :adj_list[node]) {
        if (!visited[neighbor]) {
            parent[neighbor]= node;
            DFS(neighbor, dest);
            if (found) return;
        }
    }
}

int main() {
    int n = 15;
    int m = 14;
    while(m--) 
    {
        char x,y;
        cin >>x >>y;
        int a =x -'A';
        int b =y -'A';
        adj_list[a].push_back(b);
        adj_list[b].push_back(a); 
    }

    int start= 0;     
    int dest= 14;    

    DFS(start, dest);

   
    vector<char>vc;
    while (dest!=-1) 
    {
       vc.push_back('A'+dest);
       dest= parent[dest];
    }
    reverse(vc.begin(),vc.end());

    cout <<"Path from A to O:\n";
    for (char c :vc)
     cout << c<< " ";
     cout <<"\n\n";


    cout <<"Visited nodes in DFS order:\n";
    for (int it :path) {
        cout <<(char)('A' + it)<< " ";
    }
    cout <<endl;
}
