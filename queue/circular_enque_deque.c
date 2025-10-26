// circular queue using array
#include <stdio.h>
#include <stdlib.h>

// Define a structure for the circular queue
typedef struct {
    int *arr;      // Pointer to the dynamically allocated array
    int front;     // Index of the front element
    int rear;      // Index of the rear element
    int size;      // Maximum size of the queue
} CircularQueue;

// Function to initialize the circular queue
void initializeQueue(CircularQueue *q, int size) {
    q->arr = (int *)malloc(size * sizeof(int));  // Dynamically allocate memory for the queue
    q->front = -1;   // Initialize front to -1 (queue is empty)
    q->rear = -1;    // Initialize rear to -1 (queue is empty)
    q->size = size;  // Set the maximum size of the queue
}

// Function to check if the circular queue is empty
int isEmpty(CircularQueue *q) {
    return (q->front == -1);  // Queue is empty if front is -1
}

// Function to check if the circular queue is full
int isFull(CircularQueue *q) {
    return ((q->rear + 1) % q->size == q->front);  // Queue is full if the next position of rear equals front
}

// Function to enqueue (add) an element to the circular queue
void enqueue(CircularQueue *q, int element) {
    if (isFull(q)) {  // Check if the queue is full
        printf("Queue is full! Cannot enqueue %d.\n", element);
        return;
    }

    if (isEmpty(q)) {  // If the queue is empty
        q->front = 0;  // Set front to 0
    }

    q->rear = (q->rear + 1) % q->size;  // Move rear to the next position (circularly)
    q->arr[q->rear] = element;  // Insert the new element at the rear position
    printf("%d enqueued to queue.\n", element);
}

// Function to dequeue (remove) an element from the circular queue
int dequeue(CircularQueue *q) {
    if (isEmpty(q)) {  // Check if the queue is empty
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;  // Return -1 to indicate an empty queue
    }

    int dequeuedElement = q->arr[q->front];  // Get the front element
    if (q->front == q->rear) {  // If the queue becomes empty after dequeuing
        q->front = q->rear = -1;  // Reset both front and rear to -1
    } else {
        q->front = (q->front + 1) % q->size;  // Move front to the next position (circularly)
    }

    return dequeuedElement;  // Return the dequeued element
}

// Function to display the elements of the circular queue
void displayQueue(CircularQueue *q) {
    if (isEmpty(q)) {  // Check if the queue is empty
        printf("Queue is empty! Nothing to display.\n");
        return;
    }

    printf("Queue elements: ");
    int i = q->front;
    while (1) {
        printf("%d ", q->arr[i]);  // Print the current element
        if (i == q->rear) {  // Stop when we reach the rear
            break;
        }
        i = (i + 1) % q->size;  // Move to the next position (circularly)
    }
    printf("\n");
}

// Main function to demonstrate the circular queue operations
int main() {
    int size, element, option;

    // Input the size of the circular queue from the user
    printf("Enter the size of the circular queue: ");
    scanf("%d", &size);

    // Initialize the circular queue
    CircularQueue q;
    initializeQueue(&q, size);

    // Menu-driven program for circular queue operations
    while (1) {
        // Display menu
        printf("\nCircular Queue Operations Menu:\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                // Enqueue operation
                printf("Enter the element to enqueue: ");
                scanf("%d", &element);
                enqueue(&q, element);
                break;

            case 2:
                // Dequeue operation
                element = dequeue(&q);
                if (element != -1) {
                    printf("%d dequeued from queue.\n", element);
                }
                break;

            case 3:
                // Display the queue
                displayQueue(&q);
                break;

            case 4:
                // Exit the program
                free(q.arr);  // Free the dynamically allocated memory
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}

// Time Complexity:
// Enqueue:

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Adding an element takes constant time.
// Dequeue:

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Removing an element takes constant time.
// isEmpty and isFull:

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — These checks take constant time.
// Display Queue:

// Time Complexity: 
// 𝑂
// (
// 𝑛
// )
// O(n) — Printing all elements in the queue requires traversing 
// 𝑛
// n elements in the worst case.