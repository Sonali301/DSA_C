#include <stdio.h>
#include <stdlib.h>

// Define a node for the circular queue
struct Node {
    int data; // Data part of the node
    struct Node *next; // Pointer to the next node
};

// Structure to represent the circular queue
struct CircularQueue {
    struct Node *front; // Pointer to the front node
    struct Node *rear;  // Pointer to the rear node
};

// Function to initialize the circular queue
struct CircularQueue *initializeQueue() {
    struct CircularQueue *q = (struct CircularQueue *)malloc(sizeof(struct CircularQueue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

// Function to check if the queue is empty
int isEmpty(struct CircularQueue *q) {
    return q->front == NULL;
}

// Function to check if the queue is full (not applicable in dynamic queues)
int isFull(struct CircularQueue *q) {
    // Dynamic queues do not have a fixed size limit, so they cannot be "full".
    return 0; // Always return false for a linked list-based queue
}

// Function to enqueue (add an element to the queue)
void enqueue(struct CircularQueue *q, int value) {
    // Create a new node
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (isEmpty(q)) {
        // If the queue is empty, both front and rear point to the new node
        q->front = newNode;
        q->rear = newNode;
        newNode->next = newNode; // Make it circular
    } else {
        // Insert the new node at the end and update rear
        newNode->next = q->front; // Point the new node to front to make it circular
        q->rear->next = newNode; // Update the old rear's next pointer
        q->rear = newNode;       // Update the rear pointer
    }
    printf("%d enqueued successfully!\n", value);
}

// Function to dequeue (remove an element from the queue)
int dequeue(struct CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty, cannot dequeue.\n");
        return -1; // Return an error code
    }

    int value;
    struct Node *temp = q->front; // Store the front node to free it later

    if (q->front == q->rear) {
        // If there is only one node, queue becomes empty after dequeuing
        value = temp->data;
        q->front = NULL;
        q->rear = NULL;
    } else {
        // More than one node in the queue
        value = temp->data;
        q->front = q->front->next; // Update the front pointer
        q->rear->next = q->front;  // Maintain circular property
    }

    free(temp); // Free the removed node
    printf("%d dequeued successfully!\n", value);
    return value;
}

// Function to display the elements of the queue
void display(struct CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }

    struct Node *temp = q->front;
    printf("Queue elements: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != q->front); // Loop until we reach the front again
    printf("\n");
}

int main() {
    struct CircularQueue *q = initializeQueue(); // Initialize the queue
    int choice, value;

    do {
        printf("\nCircular Queue Operations:\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Check if Empty\n");
        printf("5. Check if Full\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d", &value);
                enqueue(q, value);
                break;
            case 2:
                dequeue(q);
                break;
            case 3:
                display(q);
                break;
            case 4:
                if (isEmpty(q))
                    printf("Queue is empty.\n");
                else
                    printf("Queue is not empty.\n");
                break;
            case 5:
                if (isFull(q))
                    printf("Queue is full.\n");
                else
                    printf("Queue is not full.\n");
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while (choice != 6);

    return 0;
}
