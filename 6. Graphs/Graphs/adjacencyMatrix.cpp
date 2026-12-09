#include <iostream>
#include <vector>
using namespace std;

void addEdge(vector<vector<int>>& adj, int u, int v, bool directed = false) {
    adj[u][v] = 1;
    if (!directed) {
        adj[v][u] = 1;
    }
}

void printMatrix(const vector<vector<int>>& adj) {
    int n = adj.size();
    cout << "Adjacency Matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int vertices = 4;
    vector<vector<int>> adj(vertices, vector<int>(vertices, 0));

    addEdge(adj, 0, 1);
    addEdge(adj, 0, 2);
    addEdge(adj, 1, 2);
    addEdge(adj, 2, 3);

    printMatrix(adj);

    return 0;
}
