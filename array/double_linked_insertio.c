#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in the doubly linked list
struct Node {
    int data;            // Data part to store the value of the node
    struct Node* next;   // Pointer to the next node in the list
    struct Node* prev;   // Pointer to the previous node in the list
};

// Function to create a doubly linked list
void createDoublyLinkedList(struct Node** head, int n) {
    struct Node* newNode, *last;
    
    *head = NULL;  // Initialize the head of the list as NULL
    
    // Create n nodes
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for the new node
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        
        newNode->next = NULL;  // Set the next pointer of the new node as NULL
        newNode->prev = NULL;  // Set the previous pointer of the new node as NULL
        
        // If the list is empty, make the new node as the head
        if (*head == NULL) {
            *head = newNode;
        } else {
            last = *head;
            // Traverse to the last node of the list
            while (last->next != NULL) {
                last = last->next;
            }
            // Link the last node to the new node
            last->next = newNode;
            newNode->prev = last;  // Set the previous pointer of the new node to the last node
        }
    }
}

// Function to display the doubly linked list
void displayDoublyLinkedList(struct Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }
    
    struct Node* temp = head;
    
    // Traverse and print each node in the list
    printf("Doubly Linked List: ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");  // End of the list
}

// Function to insert a node at the beginning of the doubly linked list
void insertAtBeginning(struct Node** head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for new node
    newNode->data = data;
    newNode->next = *head;  // New node's next pointer points to the current head
    
    if (*head != NULL) {
        (*head)->prev = newNode;  // Set the current head's previous pointer to the new node
    }
    
    newNode->prev = NULL;  // Set the new node's previous pointer to NULL
    *head = newNode;       // Update head to point to the new node
    
    // Time Complexity: O(1) (constant time)
    // Space Complexity: O(1) (constant space)
}

// Function to insert a node at the end of the doubly linked list
void insertAtEnd(struct Node** head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for new node
    newNode->data = data;
    newNode->next = NULL;  // The next pointer of the new node is NULL
    
    if (*head == NULL) {
        newNode->prev = NULL;  // If the list is empty, set previous pointer to NULL
        *head = newNode;       // Make the new node the head
        return;
    }
    
    struct Node* last = *head;
    // Traverse to the last node
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = newNode;  // Link the last node to the new node
    newNode->prev = last;  // Set the new node's previous pointer to the last node
    
    // Time Complexity: O(n) (traversing to the last node)
    // Space Complexity: O(1) (constant space)
}

// Function to insert a node at a specific position in the doubly linked list
void insertAtPosition(struct Node** head, int data, int position) {
    if (position <= 0) {
        printf("Invalid position!\n");
        return;
    }

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for new node
    newNode->data = data;
    
    if (position == 1) {
        insertAtBeginning(head, data);  // If position is 1, insert at the beginning
        return;
    }
    
    struct Node* temp = *head;
    // Traverse to the node just before the desired position
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Position out of range!\n");
        return;
    }
    
    newNode->next = temp->next;  // Link new node's next to the node at position
    if (temp->next != NULL) {
        temp->next->prev = newNode;  // Update the previous pointer of the next node
    }
    
    temp->next = newNode;  // Link the previous node to the new node
    newNode->prev = temp;  // Set the new node's previous pointer to the previous node
    
    // Time Complexity: O(n) (traversing to the node before the target position)
    // Space Complexity: O(1) (constant space)
}

// Function to insert a node after a given node in the doubly linked list
void insertAfterNode(struct Node** head, int data, int value) {
    struct Node* temp = *head;
    
    // Traverse to find the node with the given value
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("Node with value %d not found!\n", value);
        return;
    }
    
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));  // Allocate memory for new node
    newNode->data = data;
    newNode->next = temp->next;  // Link new node's next to the node after the found node
    
    if (temp->next != NULL) {
        temp->next->prev = newNode;  // Update the previous pointer of the next node
    }
    
    temp->next = newNode;  // Link the found node to the new node
    newNode->prev = temp;  // Set the new node's previous pointer to the found node
    
    // Time Complexity: O(n) (traversing to find the node with the given value)
    // Space Complexity: O(1) (constant space)
}

int main() {
    struct Node* head = NULL;
    int n, choice, data, position, value;
    
    // Input the number of elements in the doubly linked list
    printf("Enter the number of elements in the doubly linked list: ");
    scanf("%d", &n);
    
    // Create the doubly linked list based on user input
    createDoublyLinkedList(&head, n);
    
    // Display the doubly linked list
    displayDoublyLinkedList(head);
    
    // Perform insertion operations based on user input
    
        printf("\nChoose the insertion operation:\n");
        printf("1. Insert at the beginning\n");
        printf("2. Insert at the end\n");
        printf("3. Insert at a specific position\n");
        printf("4. Insert after a given node\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data to insert at the beginning: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                printf("List after insertion at beginning: ");
                displayDoublyLinkedList(head);
                break;
            case 2:
                printf("Enter data to insert at the end: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                printf("List after insertion at end: ");
                displayDoublyLinkedList(head);
                break;
            case 3:
                printf("Enter data to insert and the position: ");
                scanf("%d %d", &data, &position);
                insertAtPosition(&head, data, position);
                printf("List after insertion at position %d: ", position);
                displayDoublyLinkedList(head);
                break;
            case 4:
                printf("Enter data to insert and the value of the node after which to insert: ");
                scanf("%d %d", &data, &value);
                insertAfterNode(&head, data, value);
                printf("List after insertion after node with value %d: ", value);
                displayDoublyLinkedList(head);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    
    
    return 0;
}
