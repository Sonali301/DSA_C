
// #include <stdio.h>
// #include <stdlib.h>

// #define MAX 100 // Maximum number of vertices in the graph

// // Function to implement BFS
// void bfs(int graph[MAX][MAX], int n, int start) {
//     int visited[MAX] = {0}; // Array to track visited nodes
//     int queue[MAX];         // Queue for BFS traversal
//     int front = 0, rear = 0;

//     // Start with the starting vertex
//     queue[rear++] = start; // Enqueue the start vertex
//     visited[start] = 1;    // Mark the start vertex as visited

//     printf("BFS Traversal: ");

//     while (front < rear) {
//         int current = queue[front++]; // Dequeue the front element
//         printf("%d ", current);      // Print the current node

//         // Explore all adjacent vertices of the current node
//         for (int i = 0; i < n; i++) {
//             if (graph[current][i] == 1 && !visited[i]) {
//                 queue[rear++] = i; // Enqueue the adjacent node
//                 visited[i] = 1;    // Mark it as visited
//             }
//         }
//     }
//     printf("\n");
// }

// int main() {
//     int n; // Number of vertices

//     printf("Enter the number of vertices: ");
//     scanf("%d", &n);

//     int graph[MAX][MAX]; // Adjacency matrix for the graph

//     printf("Enter the adjacency matrix:\n");
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < n; j++) {
//             scanf("%d", &graph[i][j]);
//         }
//     }

//     int start;
//     printf("Enter the starting vertex: ");
//     scanf("%d", &start);

//     // Call BFS function
//     bfs(graph, n, start);

//     return 0;
// }

// /*
// Sample Input:
// Enter the number of vertices: 7
// Enter the adjacency matrix:
// 0 1 1 0 0 0 0
// 1 0 0 1 1 0 0
// 1 0 0 0 0 1 1
// 0 1 0 0 0 0 0
// 0 1 0 0 0 0 0
// 0 0 1 0 0 0 0
// 0 0 1 0 0 0 0
// Enter the starting vertex: 0

// Sample Output:
// BFS Traversal: 0 1 2 3 4 5 6 
// */

// /*
// Time Complexity:
// - The time complexity of BFS is O(V + E), where V is the number of vertices and E is the number of edges.
// - This is because each vertex and edge is processed once in the algorithm.
// */



// this is more better
#include <stdio.h>
#include <stdlib.h>

#define MAX 100 // Maximum number of vertices

// Queue structure for BFS
struct Queue {
    int items[MAX];
    int front;
    int rear;
};

// Function to initialize the queue
void initQueue(struct Queue *q) {
    q->front = -1;
    q->rear = -1;
}

// Function to check if the queue is empty
int isEmpty(struct Queue *q) {
    return q->front == -1;
}

// Function to enqueue an element into the queue
void enqueue(struct Queue *q, int value) {
    if (q->rear == MAX - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->items[q->rear] = value;
}

// Function to dequeue an element from the queue
int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int value = q->items[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1; // Reset queue after last element is removed
    } else {
        q->front++;
    }
    return value;
}

// BFS function
void bfs(int graph[MAX][MAX], int n, int start) {
    struct Queue q;
    initQueue(&q);

    int visited[MAX] = {0}; // Array to keep track of visited nodes, initialized to 0

    // Mark the starting node as visited and enqueue it
    visited[start] = 1;
    enqueue(&q, start);

    printf("BFS Traversal: ");

    while (!isEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);

        // Traverse all adjacent vertices of the current node
        for (int i = 0; i < n; i++) {
            if (graph[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1; // Mark as visited
                enqueue(&q, i);
            }
        }
    }
    printf("\n");
}

int main() {
    int n, start;

    // Input the number of vertices
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    int graph[MAX][MAX]; // Adjacency matrix

    // Input the adjacency matrix
    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    // Input the starting vertex
    printf("Enter the starting vertex: ");
    scanf("%d", &start);

    // Perform BFS
    bfs(graph, n, start);

    return 0;
}
