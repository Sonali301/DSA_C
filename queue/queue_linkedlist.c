// queue using linked list
#include <stdio.h>
#include <stdlib.h>

// Define a node structure for the linked list
struct Node {
    int data;                // Data part of the node
    struct Node *next;       // Pointer to the next node
};

// Define a structure for the queue
typedef struct {
    struct Node *front;      // Pointer to the front node of the queue
    struct Node *rear;       // Pointer to the rear node of the queue
} Queue;

// Function to initialize the queue
void initializeQueue(Queue *q) {
    q->front = NULL;         // Set front to NULL (queue is empty)
    q->rear = NULL;          // Set rear to NULL (queue is empty)
}

// Function to check if the queue is empty
int isEmpty(Queue *q) {
    return (q->front == NULL);  // Queue is empty if front is NULL
}

// Function to check if the queue is full (linked list never really "fills")
int isFull() {
    // Dynamic memory allocation could fail if the system is out of memory
    struct Node *temp = (struct Node *)malloc(sizeof(struct Node));
    if (temp == NULL) {
        return 1;            // Return 1 if memory allocation fails (queue is full)
    }
    free(temp);              // Free the allocated memory to avoid leaks
    return 0;                // Return 0 if memory allocation succeeds (queue is not full)
}

// Function to enqueue (add) an element to the queue
void enqueue(Queue *q, int element) {
    struct Node *newnode = (struct Node *)malloc(sizeof(struct Node));  // Allocate memory for the new node
    if (newnode == NULL) {        // Check if memory allocation failed
        printf("Memory allocation failed! Cannot enqueue.\n");
        return;
    }

    newnode->data = element;      // Set the data of the new node
    newnode->next = NULL;         // Set the next pointer to NULL

    if (isEmpty(q)) {             // If the queue is empty
        q->front = newnode;       // Set both front and rear to the new node
        q->rear = newnode;
    } else {
        q->rear->next = newnode;  // Link the new node at the end of the queue
        q->rear = newnode;        // Update the rear pointer to the new node
    }
    printf("%d enqueued to the queue.\n", element);
}

// Function to dequeue (remove) an element from the queue
int dequeue(Queue *q) {
    if (isEmpty(q)) {             // Check if the queue is empty
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;               // Return -1 to indicate the queue is empty
    }

    struct Node *temp = q->front;  // Store the front node in a temporary pointer
    int dequeuedElement = temp->data;  // Get the data of the front node
    q->front = q->front->next;        // Move the front pointer to the next node

    if (q->front == NULL) {        // If the queue becomes empty after dequeuing
        q->rear = NULL;            // Set the rear pointer to NULL as well
    }

    free(temp);                    // Free the memory of the dequeued node
    printf("%d dequeued from the queue.\n", dequeuedElement);
    return dequeuedElement;        // Return the dequeued element
}

// Function to display the elements of the queue
void displayQueue(Queue *q) {
    if (isEmpty(q)) {             // Check if the queue is empty
        printf("Queue is empty! Nothing to display.\n");
        return;
    }

    printf("Queue elements: ");
    struct Node *current = q->front;  // Start from the front node
    while (current != NULL) {
        printf("%d ", current->data);  // Print the data of the current node
        current = current->next;       // Move to the next node
    }
    printf("\n");
}

// Main function to demonstrate the queue operations
int main() {
    Queue q;
    int choice, element;

    initializeQueue(&q);  // Initialize the queue

    while (1) {
        // Display menu
        printf("\nQueue Operations:\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the element to enqueue: ");
                scanf("%d", &element);
                enqueue(&q, element);
                break;

            case 2:
                dequeue(&q);
                break;

            case 3:
                displayQueue(&q);
                break;

            case 4:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}


// Time Complexity:
// Enqueue: 
// 𝑂
// (
// 1
// )
// O(1) — Adding a node at the rear is constant time.
// Dequeue: 
// 𝑂
// (
// 1
// )
// O(1) — Removing a node from the front is constant time.
// Display: 
// 𝑂
// (
// 𝑛
// )
// O(n), where 
// 𝑛
// n is the number of elements in the queue.