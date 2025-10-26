#include <stdio.h>
#include <limits.h>

#define MAX 100 // Maximum number of vertices in the graph

// Function to find the vertex with the minimum key value, from the set of vertices not yet included in MST
int minKey(int key[], int included[], int V) {
    int min = INT_MAX, min_index;

    for (int v = 0; v < V; v++) {
        if (!included[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

// Function to print the constructed MST stored in parent[]
void printMST(int parent[], int graph[MAX][MAX], int V) {
    printf("Edge \tWeight\n");
    for (int i = 1; i < V; i++) {
        printf("%d - %d \t%d\n", parent[i], i, graph[i][parent[i]]);
    }
}

// Function to implement Prim's Algorithm
void primMST(int graph[MAX][MAX], int V) {
    int parent[V];   // Array to store the constructed MST
    int key[V];      // Key values used to pick the minimum weight edge
    int included[V]; // Boolean array to track vertices included in MST

    // Initialize all keys as infinite and included[] as false
    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        included[i] = 0;
    }

    key[0] = 0;      // Start from the first vertex (key value 0)
    parent[0] = -1;  // First node is always the root of MST

    // MST will have V vertices
    for (int count = 0; count < V - 1; count++) {
        // Pick the minimum key vertex not yet included in MST
        int u = minKey(key, included, V);

        included[u] = 1; // Include the picked vertex in MST

        // Update key value and parent index of adjacent vertices of the picked vertex
        for (int v = 0; v < V; v++) {
            // Update the key only if graph[u][v] is non-zero, vertex v is not included,
            // and the weight of the edge is smaller than the current key[v]
            if (graph[u][v] && !included[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    // Print the constructed MST
    printMST(parent, graph, V);
}

int main() {
    int V; // Number of vertices
    int graph[MAX][MAX]; // Adjacency matrix representation of the graph

    // Input the number of vertices
    printf("Enter the number of vertices: ");
    scanf("%d", &V);

    // Input the graph as an adjacency matrix
    printf("Enter the adjacency matrix (enter 0 if there is no edge):\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    // Run Prim's algorithm
    primMST(graph, V);

    return 0;
}
