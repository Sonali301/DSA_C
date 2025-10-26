#include <stdio.h>
#include <stdlib.h>

// Define structure for a node in the linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to create and return a new node with user input data
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node)); // Allocate memory for new node
    newNode->data = data;  // Assign data to the node
    newNode->next = NULL;  // Set next to NULL initially
    return newNode; // Return the new node
}


// Function to display the linked list
void displayList(struct Node* head) {
    struct Node* temp = head; // Start from the head of the list
    if (temp == NULL) {
        printf("The list is empty.\n");
        return;
    }
    printf("List elements: ");
    while (temp != NULL) { // Traverse the list until the end
        printf("%d ", temp->data);  // Print current node's data
        temp = temp->next;  // Move to the next node
    }
    printf("\n");
}

// Function to insert a node at the beginning
void insertAtBeginning(struct Node** head, int data) {
    struct Node* newNode = createNode(data); // Create new node
    newNode->next = *head;  // Point new node to the current head
    *head = newNode;  // Update head to the new node
}

// Function to insert a node at the end
void insertAtEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data); // Create new node
    if (*head == NULL) {
        *head = newNode;  // If the list is empty, set new node as head
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {  // Traverse until the last node
        temp = temp->next;
    }
    temp->next = newNode;  // Set the last node's next to the new node
}

// Function to insert a node after a given node
void insertAfter(struct Node* prevNode, int data) {
    if (prevNode == NULL) {
        printf("The given previous node cannot be NULL.\n");
        return;
    }
    struct Node* newNode = createNode(data); // Create new node
    newNode->next = prevNode->next;  // Link the new node to the next of the previous node
    prevNode->next = newNode;  // Link the previous node to the new node
}

// Function to insert a node at a given position
void insertAtPosition(struct Node** head, int position, int data) {
    struct Node* newNode = createNode(data); // Create new node
    if (position == 0) {  // If the position is 0, insert at the beginning
        insertAtBeginning(head, data);
        return;
    }
    struct Node* temp = *head;
    for (int i = 0; i < position - 1; i++) {  // Traverse to the node before the given position
        if (temp == NULL) {
            printf("The position is out of range.\n");
            return;
        }
        temp = temp->next;
    }
    newNode->next = temp->next;  // Link the new node to the next of the current node
    temp->next = newNode;  // Link the current node to the new node
}

int main() {


    struct Node* head = NULL; // Initialize the head of the linked list
    int n, data, position, choice, afterData;

    // Take input for number of elements in the linked list
    printf("Enter the number of elements in the linked list: ");
    scanf("%d", &n);

    // Create linked list by taking user input for each node
    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &data);
        insertAtEnd(&head, data);  // Insert the new node at the end of the list
    }

    // Main menu for insertion operations
    do {
        printf("\nMenu:\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Insert after a Given Node\n");
        printf("5. Display List\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Inserting at the beginning
                printf("Enter data to insert at the beginning: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;
            case 2:
                // Inserting at the end
                printf("Enter data to insert at the end: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                break;
            case 3:
                // Inserting at a specific position
                printf("Enter position to insert at: ");
                scanf("%d", &position);
                printf("Enter data to insert: ");
                scanf("%d", &data);
                insertAtPosition(&head, position, data);
                break;
            case 4:
                // Inserting after a given node
                printf("Enter data of the node after which you want to insert: ");
                scanf("%d", &afterData);
                printf("Enter data to insert after node: ");
                scanf("%d", &data);
                {
                    struct Node* temp = head;
                    while (temp != NULL && temp->data != afterData) {
                        temp = temp->next;
                    }
                    if (temp != NULL) {
                        insertAfter(temp, data);  // Insert after the found node
                    } else {
                        printf("Node with data %d not found.\n", afterData);
                    }
                }
                break;
            case 5:
                // Displaying the list
                displayList(head);
                break;
            case 6:
                // Exit the program
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 6);  // Keep the menu running until the user exits

    return 0;
}
