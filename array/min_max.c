#include <stdio.h>
#include <stdlib.h>
#include <limits.h> // For INT_MIN and INT_MAX

// Define a structure for a node in the linked list
struct Node {
    int data; // Data part of the node
    struct Node* next; // Pointer to the next node
};

// Function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node)); // Allocate memory for the node
    newNode->data = value; // Assign the data value
    newNode->next = NULL; // Initialize the next pointer to NULL
    return newNode;
}

// Function to find the maximum and minimum elements in the linked list
void findMinMax(struct Node* head) {
    if (head == NULL) { // Check if the list is empty
        printf("The linked list is empty.\n");
        return;
    }

    int max = INT_MIN; // Initialize max to the smallest integer value
    int min = INT_MAX; // Initialize min to the largest integer value

    struct Node* current = head; // Start traversing from the head node
    while (current != NULL) { // Loop until the end of the linked list
        if (current->data > max) { // Update max if current data is greater
            max = current->data;
        }
        if (current->data < min) { // Update min if current data is smaller
            min = current->data;
        }
        current = current->next; // Move to the next node
    }

    // Display the maximum and minimum values
    printf("Maximum element: %d\n", max);
    printf("Minimum element: %d\n", min);
}

// Function to display the linked list
void displayList(struct Node* head) {
    if (head == NULL) { // Check if the list is empty
        printf("The linked list is empty.\n");
        return;
    }

    struct Node* current = head; // Start traversing from the head node
    printf("Linked list elements: ");
    while (current != NULL) { // Loop until the end of the linked list
        printf("%d ", current->data); // Print the data
        current = current->next; // Move to the next node
    }
    printf("\n");
}

int main() {
    struct Node* head = NULL; // Initialize the head pointer to NULL
    struct Node* temp = NULL; // Temporary pointer for node creation
    int n, value;

    // Take the number of elements from the user
    printf("Enter the number of elements in the linked list: ");
    scanf("%d", &n);

    // Take input from the user and create the linked list
    for (int i = 0; i < n; i++) {
        printf("Enter value for node %d: ", i + 1);
        scanf("%d", &value);

        struct Node* newNode = createNode(value); // Create a new node
        if (head == NULL) { // If the list is empty, set head to the new node
            head = newNode;
        } else { // Otherwise, link the new node at the end of the list
            temp->next = newNode;
        }
        temp = newNode; // Update the temp pointer
    }

    // Display the linked list
    displayList(head);

    // Find and display the maximum and minimum elements
    findMinMax(head);

    // Free allocated memory (optional but good practice)
    struct Node* current = head;
    while (current != NULL) {
        struct Node* next = current->next;
        free(current); // Free memory of the current node
        current = next;
    }

    return 0;
}
