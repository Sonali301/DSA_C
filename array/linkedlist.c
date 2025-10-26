#include <stdio.h>
#include <stdlib.h>

// Structure of a node in a singly linked list
struct Node {
    int data;            // Data to store the value of the node
    struct Node *next;   // Pointer to the next node in the list
};

// Function to create a new node with the given value
struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for new node
    if (newNode == NULL) {  // Check if memory allocation failed
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data = value;  // Set the data of the node
    newNode->next = NULL;    // Set the next pointer to NULL (end of the list)
    return newNode;  // Return the new node
}

// Function to traverse and print the linked list
void traverseList(struct Node *head) {
    if (head == NULL) {  // Check if the list is empty
        printf("The list is empty\n");
        return;
    }
    
    struct Node *temp = head;  // Temporary pointer to traverse the list
    while (temp != NULL) {  // Traverse till the end of the list
        printf("%d -> ", temp->data);  // Print the data of the current node
        temp = temp->next;  // Move to the next node
    }
    printf("NULL\n");  // Print NULL at the end to represent the end of the list
}

int main() {
    struct Node *head = NULL;  // Pointer to the first node of the list
    struct Node *tail = NULL;  // Pointer to the last node of the list
    int n, value;

    // Taking the number of elements in the list as input
    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter value for node %d: ", i + 1);
        scanf("%d", &value);

        // Create a new node with the entered value
        struct Node *newNode = createNode(value);
        if (newNode == NULL) {
            return 1;  // Exit the program if memory allocation fails
        }

        if (head == NULL) {  // If the list is empty, new node becomes the head
            head = newNode;
        } else {  // Otherwise, attach the new node at the end of the list
            tail->next = newNode;
        }

        tail = newNode;  // Move the tail pointer to the new node
    }

    // Traverse and print the list
    printf("The created linked list is: ");
    traverseList(head);

    return 0;
}
