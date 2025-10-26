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

// Deletion at the beginning of the doubly linked list
void deleteAtBeginning(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;
    
    // If there's only one node
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
    } else {
        *head = (*head)->next;  // Move head to the next node
        (*head)->prev = NULL;   // Set the previous pointer of the new head to NULL
        free(temp);  // Free the old head node
    }
    
    // Time Complexity: O(1) if the list has only one node, O(1) for more than one node
    // Space Complexity: O(1)
}

// Deletion at the end of the doubly linked list
void deleteAtEnd(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;
    
    // If there's only one node
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }
    
    // Traverse to the last node
    while (temp->next != NULL) {
        temp = temp->next;
    }
    
    struct Node* lastNode = temp;
    lastNode->prev->next = NULL;  // The second-to-last node's next pointer should be NULL
    free(lastNode);  // Free the last node
    
    // Time Complexity: O(n), because we need to traverse to the last node
    // Space Complexity: O(1)
}

// Deletion at a specific position in the doubly linked list
void deleteAtPosition(struct Node** head, int position) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }
    
    struct Node* temp = *head;
    
    // If deleting the first node
    if (position == 1) {
        deleteAtBeginning(head);
        return;
    }
    
    // Traverse to the node just before the one to delete
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
    }
    
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return;
    }
    
    struct Node* nodeToDelete = temp->next;
    temp->next = temp->next->next;  // Bypass the node to delete
    if (temp->next != NULL) {
        temp->next->prev = temp;  // Set the previous pointer of the next node to the current node
    }
    free(nodeToDelete);  // Free the deleted node
    
    // Time Complexity: O(n), because we traverse the list to find the node at the given position
    // Space Complexity: O(1)
}

// Deletion after a given node in the doubly linked list
void deleteAfterNode(struct Node** head, int value) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;
    
    // Find the node with the given value
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }
    
    if (temp == NULL || temp->next == NULL) {
        printf("Node not found or no node to delete after it.\n");
        return;
    }
    
    struct Node* nodeToDelete = temp->next;
    temp->next = temp->next->next;  // Bypass the node to delete
    if (temp->next != NULL) {
        temp->next->prev = temp;  // Set the previous pointer of the next node to the current node
    }
    free(nodeToDelete);  // Free the deleted node
    
    // Time Complexity: O(n), because we traverse the list to find the node with the given value
    // Space Complexity: O(1)
}

int main() {
    struct Node* head = NULL;
    int n, choice, value, position;
    
    // Input the number of elements in the doubly linked list
    printf("Enter the number of elements in the doubly linked list: ");
    scanf("%d", &n);
    
    // Create the doubly linked list based on user input
    createDoublyLinkedList(&head, n);
    
    // Display the doubly linked list
    printf("The doubly linked list is: ");
    displayDoublyLinkedList(head);
    
    // Perform deletion operations based on user input
    do {
        printf("\nChoose the deletion operation:\n");
        printf("1. Delete at beginning\n");
        printf("2. Delete at end\n");
        printf("3. Delete at specific position\n");
        printf("4. Delete after a given node\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                deleteAtBeginning(&head);
                printf("List after deletion at beginning: ");
                displayDoublyLinkedList(head);
                break;
            case 2:
                deleteAtEnd(&head);
                printf("List after deletion at end: ");
                displayDoublyLinkedList(head);
                break;
            case 3:
                printf("Enter the position to delete: ");
                scanf("%d", &position);
                deleteAtPosition(&head, position);
                printf("List after deletion at position: ");
                displayDoublyLinkedList(head);
                break;
            case 4:
                printf("Enter the value of the node after which you want to delete: ");
                scanf("%d", &value);
                deleteAfterNode(&head, value);
                printf("List after deletion after node with value %d: ", value);
                displayDoublyLinkedList(head);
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
