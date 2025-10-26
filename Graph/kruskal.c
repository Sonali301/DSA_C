#include <stdio.h>
#include <stdlib.h>

// Structure to represent an edge in the graph
struct Edge {
    int src, dest, weight; // Source, destination, and weight of the edge
};

// Structure to represent a graph
struct Graph {
    int V, E; // Number of vertices and edges
    struct Edge* edges; // Array of edges
};

// Structure to represent a subset for union-find
struct Subset {
    int parent; // Parent of the subset
    int rank;   // Rank of the subset
};

// Function to create a graph with V vertices and E edges
struct Graph* createGraph(int V, int E) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph)); // Allocate memory for the graph
    graph->V = V; // Set number of vertices
    graph->E = E; // Set number of edges
    graph->edges = (struct Edge*)malloc(E * sizeof(struct Edge)); // Allocate memory for edges
    return graph;
}

// Function to find the subset of an element (uses path compression)
int find(struct Subset subsets[], int i) {
    // If the element is not its own parent, recursively find the parent
    if (subsets[i].parent != i) {
        subsets[i].parent = find(subsets, subsets[i].parent);
    }
    return subsets[i].parent;
}

// Function to perform the union of two subsets (uses union by rank)
void Union(struct Subset subsets[], int x, int y) {
    int xroot = find(subsets, x); // Find root of subset x
    int yroot = find(subsets, y); // Find root of subset y

    // Attach smaller rank tree under root of higher rank tree
    if (subsets[xroot].rank < subsets[yroot].rank) {
        subsets[xroot].parent = yroot;
    } else if (subsets[xroot].rank > subsets[yroot].rank) {
        subsets[yroot].parent = xroot;
    } else {
        // If ranks are same, make one root and increase its rank
        subsets[yroot].parent = xroot;
        subsets[xroot].rank++;
    }
}

// Comparison function for qsort to sort edges by weight
int compareEdges(const void* a, const void* b) {
    struct Edge* edgeA = (struct Edge*)a;
    struct Edge* edgeB = (struct Edge*)b;
    return edgeA->weight - edgeB->weight; // Sort in ascending order of weights
}

// Function to implement Kruskal's algorithm
void KruskalMST(struct Graph* graph) {
    int V = graph->V; // Number of vertices in the graph
    struct Edge result[V]; // Array to store the resulting MST
    int e = 0; // Index for result[]
    int i = 0; // Index for sorted edges

    // Step 1: Sort all the edges in non-decreasing order of their weight
    qsort(graph->edges, graph->E, sizeof(graph->edges[0]), compareEdges);

    // Allocate memory for creating subsets
    struct Subset* subsets = (struct Subset*)malloc(V * sizeof(struct Subset));

    // Create V subsets with single elements
    for (int v = 0; v < V; v++) {
        subsets[v].parent = v; // Each vertex is its own parent
        subsets[v].rank = 0;   // Initialize rank as 0
    }

    // Number of edges in MST will be V-1
    while (e < V - 1 && i < graph->E) {
        // Step 2: Pick the smallest edge. Increment the index for next iteration
        struct Edge nextEdge = graph->edges[i++];

        int x = find(subsets, nextEdge.src); // Find root of source vertex
        int y = find(subsets, nextEdge.dest); // Find root of destination vertex

        // If including this edge does not cause a cycle, include it in result
        if (x != y) {
            result[e++] = nextEdge; // Add edge to result
            Union(subsets, x, y);  // Union the two subsets
        }
    }

    // Print the result
    printf("Edges in the Minimum Spanning Tree (MST):\n");
    for (i = 0; i < e; i++) {
        printf("%d -- %d == %d\n", result[i].src, result[i].dest, result[i].weight);
    }

    // Free allocated memory
    free(subsets);
}

int main() {
    int V, E; // Number of vertices and edges

    // Input number of vertices and edges
    printf("Enter the number of vertices: ");
    scanf("%d", &V);
    printf("Enter the number of edges: ");
    scanf("%d", &E);

    struct Graph* graph = createGraph(V, E); // Create a graph

    // Input the edges of the graph
    printf("Enter the edges (source, destination, weight):\n");
    for (int i = 0; i < E; i++) {
        printf("Edge %d: ", i + 1);
        scanf("%d %d %d", &graph->edges[i].src, &graph->edges[i].dest, &graph->edges[i].weight);
    }

    // Run Kruskal's algorithm
    KruskalMST(graph);

    // Free allocated memory
    free(graph->edges);
    free(graph);
    return 0;
}
