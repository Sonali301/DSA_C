#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in the circular linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to create a circular linked list
void createCircularList(struct Node** head, int n) {
    struct Node* newNode, *last;
    
    *head = NULL; // Initially, the list is empty
    
    // Create n nodes
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        
        // If this is the first node, set it as head
        if (*head == NULL) {
            *head = newNode;
            newNode->next = *head;  // Point to itself, making it circular
        } else {
            last = *head;
            // Traverse to the last node
            while (last->next != *head) {
                last = last->next;
            }
            last->next = newNode; // Link the last node to the new node
            newNode->next = *head; // Link the new node to the head, making it circular
        }
    }
}

// Function to display the circular linked list
void displayCircularList(struct Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }
    
    struct Node* temp = head;
    
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);  // Stop when we come back to the head
    
    printf("(head)\n");
}

// Function to insert at the beginning of the circular linked list
void insertAtBeginning(struct Node** head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    
    if (*head == NULL) {
        *head = newNode;
        newNode->next = *head; // Point to itself, making it circular
    } else {
        struct Node* last = *head;
        // Traverse to the last node
        while (last->next != *head) {
            last = last->next;
        }
        last->next = newNode; // Last node's next points to the new node
        newNode->next = *head; // New node's next points to the head
        *head = newNode; // Move head to the new node
    }
    
    // Time Complexity: O(1) (Constant time)
    // Space Complexity: O(1) (Constant space)
}

// Function to insert at the end of the circular linked list
void insertAtEnd(struct Node** head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    
    if (*head == NULL) {
        *head = newNode;
        newNode->next = *head; // Point to itself, making it circular
    } else {
        struct Node* last = *head;
        // Traverse to the last node
        while (last->next != *head) {
            last = last->next;
        }
        last->next = newNode; // Last node's next points to the new node
        newNode->next = *head; // New node's next points to the head
    }
    
    // Time Complexity: O(n) (Traverse the list to find the last node)
    // Space Complexity: O(1) (Constant space)
}

// Function to insert at a specific position in the circular linked list
void insertAtPosition(struct Node** head, int data, int position) {
    if (position == 1) {
        insertAtBeginning(head, data);
        return;
    }

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    struct Node* temp = *head;
    
    // Traverse to the node just before the desired position
    for (int i = 1; i < position - 1; i++) {
        temp = temp->next;
        if (temp == *head) {
            printf("Position out of range.\n");
            return;
        }
    }

    newNode->next = temp->next; // New node's next points to the next node
    temp->next = newNode; // Current node's next points to the new node
    
    // Time Complexity: O(n) (Traverse the list to find the insertion point)
    // Space Complexity: O(1) (Constant space)
}

// Function to insert after a given node in the circular linked list
void insertAfterNode(struct Node** head, int data, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    
    struct Node* temp = *head;
    
    // Traverse to find the node with the given value
    while (temp != NULL) {
        if (temp->data == value) {
            newNode->next = temp->next; // New node's next points to the node after the current node
            temp->next = newNode; // Current node's next points to the new node
            return;
        }
        temp = temp->next;
        if (temp == *head) break; // Stop if we've come back to the head (circular list)
    }
    
    printf("Node with value %d not found.\n", value);
    
    // Time Complexity: O(n) (Traverse the list to find the node with the given value)
    // Space Complexity: O(1) (Constant space)
}

int main() {
    struct Node* head = NULL;
    int n, choice, data, position, value;
    
    // Input the number of elements in the circular linked list
    printf("Enter the number of elements in the circular linked list: ");
    scanf("%d", &n);
    
    // Create the circular linked list with user input
    createCircularList(&head, n);
    
    // Display the circular linked list
    displayCircularList(head);
    
    // Perform insertion operations based on user input
    do {
        printf("\nChoose the insertion operation:\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at specific position\n");
        printf("4. Insert after a given node\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter data to insert at beginning: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                printf("List after insertion at beginning: ");
                displayCircularList(head);
                break;
            case 2:
                printf("Enter data to insert at end: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                printf("List after insertion at end: ");
                displayCircularList(head);
                break;
            case 3:
                printf("Enter data to insert and position: ");
                scanf("%d %d", &data, &position);
                insertAtPosition(&head, data, position);
                printf("List after insertion at position: ");
                displayCircularList(head);
                break;
            case 4:
                printf("Enter data to insert and value after which to insert: ");
                scanf("%d %d", &data, &value);
                insertAfterNode(&head, data, value);
                printf("List after insertion after node with value %d: ", value);
                displayCircularList(head);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}
