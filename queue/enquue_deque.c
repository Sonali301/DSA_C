// queue using array
#include <stdio.h>
#include <stdlib.h>

// Structure for Queue
typedef struct {
    int *arr;       // Pointer to an array for storing queue elements
    int front;      // Index of the front element
    int rear;       // Index of the rear element
    int size;       // Maximum size of the queue
} Queue;

// Function to initialize the queue with a given size
void initializeQueue(Queue *q, int size) {
    q->arr = (int *)malloc(size * sizeof(int));  // Dynamically allocate memory for queue
    q->front = -1;   // Queue is empty initially
    q->rear = -1;    // Queue is empty initially
    q->size = size;  // Set the maximum size of the queue
}

// Function to check if the queue is empty
int isEmpty(Queue *q) {
    return (q->front == -1);  // Queue is empty if front is -1
}

// Function to check if the queue is full
int isFull(Queue *q) {
    return (q->rear == q->size - 1);  // Queue is full if rear is at the last index
}

// Function to enqueue (add an element to the queue)
void enqueue(Queue *q, int element) {
    if (isFull(q)) {
        printf("Queue is full! Cannot enqueue.\n");
        return;
    }

    if (q->front == -1) {
        q->front = 0;  // If queue was empty, set front to 0
    }

    q->rear++;  // Move rear to the next position
    q->arr[q->rear] = element;  // Add the element at the rear position
    printf("%d enqueued to queue\n", element);
}

// Function to dequeue (remove an element from the queue)
int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;  // Return -1 if the queue is empty
    }

    int dequeuedElement = q->arr[q->front];  // Get the element to dequeue
    if (q->front == q->rear) {
        q->front = q->rear = -1;  // If queue becomes empty after dequeue, reset front and rear
    } else {
        q->front++;  // Move front to the next position
    }

    return dequeuedElement;  // Return the dequeued element
}

// Function to display the elements of the queue
void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! Nothing to display.\n");
        return;
    }

    printf("Queue elements: ");
    for (int i = q->front; i <= q->rear; i++) {
        printf("%d ", q->arr[i]);
    }
    printf("\n");
}

// Main function to run the program
int main() {
    int size, numElements, element, option;

    // Taking the size of the queue from the user
    printf("Enter the size of the queue: ");
    scanf("%d", &size);

    // Initialize the queue with the specified size
    Queue q;
    initializeQueue(&q, size);

    // Take the number of operations to perform
    while (1) {
        // Display the menu
        printf("\nQueue Operations Menu:\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                // Enqueue operation
                if (isFull(&q)) {
                    printf("Queue is full! Cannot enqueue.\n");
                } else {
                    printf("Enter the element to enqueue: ");
                    scanf("%d", &element);
                    enqueue(&q, element);
                }
                break;

            case 2:
                // Dequeue operation
                element = dequeue(&q);
                if (element != -1) {
                    printf("%d dequeued from queue\n", element);
                }
                break;

            case 3:
                // Display queue operation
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
// Enqueue (enqueue):

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Adding an element at the rear index takes constant time.
// Dequeue (dequeue):

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Removing an element from the front index takes constant time.
// isEmpty (isEmpty):

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Checking if front == -1 is a constant-time operation.
// isFull (isFull):

// Time Complexity: 
// 𝑂
// (
// 1
// )
// O(1) — Checking if rear == size - 1 is a constant-time operation.
// Display Queue (displayQueue):

// Time Complexity: 
// 𝑂
// (
// 𝑛
// )
// O(n) — In the worst case, all elements in the queue are printed.
 