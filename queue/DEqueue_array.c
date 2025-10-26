// DEqueue using array
#include <stdio.h>
#include <stdlib.h>

// Define a structure for the Deque
typedef struct {
    int *arr;         // Dynamic array to store deque elements
    int front;        // Index of the front element
    int rear;         // Index of the rear element
    int size;         // Maximum size of the deque
} Deque;

// Function to initialize the deque
void initializeDeque(Deque *dq, int size) {
    dq->arr = (int *)malloc(size * sizeof(int)); // Allocate memory for the deque
    dq->front = -1;                             // Initialize front to -1 (empty state)
    dq->rear = -1;                              // Initialize rear to -1 (empty state)
    dq->size = size;                            // Set the maximum size of the deque
}

// Function to check if the deque is empty
int isEmpty(Deque *dq) {
    return (dq->front == -1);                   // Deque is empty if front is -1
}

// Function to check if the deque is full
int isFull(Deque *dq) {
    return ((dq->front == 0 && dq->rear == dq->size - 1) || (dq->rear + 1 == dq->front));
}

// Function to insert an element at the front of the deque
void enqueueFront(Deque *dq, int element) {
    if (isFull(dq)) {                           // Check if the deque is full
        printf("Deque is full! Cannot enqueue at the front.\n");
        return;
    }

    if (isEmpty(dq)) {                          // If the deque is empty
        dq->front = dq->rear = 0;              // Set front and rear to 0
    } else if (dq->front == 0) {               // If front is at the beginning
        dq->front = dq->size - 1;              // Wrap around to the end
    } else {
        dq->front--;                           // Move front one position backward
    }

    dq->arr[dq->front] = element;              // Insert the element at the front
    printf("%d enqueued at the front.\n", element);
}

// Function to insert an element at the rear of the deque
void enqueueRear(Deque *dq, int element) {
    if (isFull(dq)) {                           // Check if the deque is full
        printf("Deque is full! Cannot enqueue at the rear.\n");
        return;
    }

    if (isEmpty(dq)) {                          // If the deque is empty
        dq->front = dq->rear = 0;              // Set front and rear to 0
    } else if (dq->rear == dq->size - 1) {     // If rear is at the end
        dq->rear = 0;                          // Wrap around to the beginning
    } else {
        dq->rear++;                            // Move rear one position forward
    }

    dq->arr[dq->rear] = element;               // Insert the element at the rear
    printf("%d enqueued at the rear.\n", element);
}

// Function to remove an element from the front of the deque
int dequeueFront(Deque *dq) {
    if (isEmpty(dq)) {                          // Check if the deque is empty
        printf("Deque is empty! Cannot dequeue from the front.\n");
        return -1;
    }

    int element = dq->arr[dq->front];          // Get the element at the front

    if (dq->front == dq->rear) {               // If the deque has only one element
        dq->front = dq->rear = -1;             // Reset to empty state
    } else if (dq->front == dq->size - 1) {    // If front is at the end
        dq->front = 0;                         // Wrap around to the beginning
    } else {
        dq->front++;                           // Move front one position forward
    }

    printf("%d dequeued from the front.\n", element);
    return element;                            // Return the dequeued element
}

// Function to remove an element from the rear of the deque
int dequeueRear(Deque *dq) {
    if (isEmpty(dq)) {                          // Check if the deque is empty
        printf("Deque is empty! Cannot dequeue from the rear.\n");
        return -1;
    }

    int element = dq->arr[dq->rear];           // Get the element at the rear

    if (dq->front == dq->rear) {               // If the deque has only one element
        dq->front = dq->rear = -1;             // Reset to empty state
    } else if (dq->rear == 0) {                // If rear is at the beginning
        dq->rear = dq->size - 1;               // Wrap around to the end
    } else {
        dq->rear--;                            // Move rear one position backward
    }

    printf("%d dequeued from the rear.\n", element);
    return element;                            // Return the dequeued element
}

// Function to get the element at the front of the deque
int getFront(Deque *dq) {
    if (isEmpty(dq)) {                          // Check if the deque is empty
        printf("Deque is empty! No front element.\n");
        return -1;
    }
    return dq->arr[dq->front];                 // Return the front element
}

// Function to get the element at the rear of the deque
int getRear(Deque *dq) {
    if (isEmpty(dq)) {                          // Check if the deque is empty
        printf("Deque is empty! No rear element.\n");
        return -1;
    }
    return dq->arr[dq->rear];                  // Return the rear element
}

// Function to display the elements of the deque
void displayDeque(Deque *dq) {
    if (isEmpty(dq)) {                          // Check if the deque is empty
        printf("Deque is empty! Nothing to display.\n");
        return;
    }

    printf("Deque elements: ");
    int i = dq->front;
    while (1) {
        printf("%d ", dq->arr[i]);            // Print the current element
        if (i == dq->rear) {
            break;                             // Stop when we reach the rear
        }
        i = (i + 1) % dq->size;                // Move to the next element (circular)
    }
    printf("\n");
}

// Main function to demonstrate deque operations
int main() {
    Deque dq;
    int size, choice, element;

    printf("Enter the size of the deque: ");
    scanf("%d", &size);
    initializeDeque(&dq, size);                // Initialize the deque

    while (1) {
        // Display menu
        printf("\nDeque Operations:\n");
        printf("1. Enqueue Front\n");
        printf("2. Enqueue Rear\n");
        printf("3. Dequeue Front\n");
        printf("4. Dequeue Rear\n");
        printf("5. Get Front\n");
        printf("6. Get Rear\n");
        printf("7. Display Deque\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the element to enqueue at the front: ");
                scanf("%d", &element);
                enqueueFront(&dq, element);
                break;

            case 2:
                printf("Enter the element to enqueue at the rear: ");
                scanf("%d", &element);
                enqueueRear(&dq, element);
                break;

            case 3:
                dequeueFront(&dq);
                break;

            case 4:
                dequeueRear(&dq);
                break;

            case 5:
                printf("Front element: %d\n", getFront(&dq));
                break;

            case 6:
                printf("Rear element: %d\n", getRear(&dq));
                break;

            case 7:
                displayDeque(&dq);
                break;

            case 8:
                printf("Exiting...\n");
                free(dq.arr);                 // Free the allocated memory
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
