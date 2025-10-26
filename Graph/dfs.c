#include <stdio.h>
#define MAX 100 // Maximum number of vertices

// Function to perform DFS
void dfs(int graph[MAX][MAX], int n, int visited[MAX], int start) {
    printf("%d ", start); // Print the current vertex as part of the DFS traversal
    visited[start] = 1;   // Mark the current vertex as visited

    // Loop through all vertices to find adjacent vertices
    for (int i = 0; i < n; i++) {
        // If there's an edge and the vertex is not visited
        if (graph[start][i] == 1 && visited[i] == 0) {
            dfs(graph, n, visited, i); // Recursively call DFS on the adjacent vertex
        }
    }
}

int main() {
    int n, start; // Variables to store number of vertices and the starting vertex

    // Input the number of vertices
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    int graph[MAX][MAX]; // Adjacency matrix to represent the graph
    int visited[MAX] = {0}; // Array to keep track of visited nodes, initialized to 0

    // Input the adjacency matrix
    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]); // Read edge information between vertices
        }
    }

    // Input the starting vertex for DFS traversal
    printf("Enter the starting vertex: ");
    scanf("%d", &start);

    printf("DFS Traversal: ");
    dfs(graph, n, visited, start); // Perform DFS starting from the given vertex

    return 0; // End of the program
}
