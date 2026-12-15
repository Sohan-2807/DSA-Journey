#include <stdio.h>
#include <stdbool.h>

#define V 4

void addEdge(int adj[V][V], int u, int v, bool directed) {
    if (u < 0 || u >= V || v < 0 || v >= V) {
        return;
    }
    adj[u][v] = 1;
    if (!directed) {
        adj[v][u] = 1;
    }
}

void removeEdge(int adj[V][V], int u, int v, bool directed) {
    if (u < 0 || u >= V || v < 0 || v >= V) {
        return;
    }
    adj[u][v] = 0;
    if (!directed) {
        adj[v][u] = 0;
    }
}

void printMatrix(int adj[V][V]) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int adj[V][V] = {0};

    addEdge(adj, 0, 1, false);
    addEdge(adj, 0, 2, false);
    addEdge(adj, 1, 2, false);
    addEdge(adj, 2, 3, false);

    printMatrix(adj);

    removeEdge(adj, 1, 2, false);
    printf("\nAfter removing edge (1, 2):\n");
    printMatrix(adj);

    return 0;
}
