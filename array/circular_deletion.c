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
    
    *head = NULL;  // Initialize the head as NULL
    
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        
        // If the list is empty, set the new node as the head
        if (*head == NULL) {
            *head = newNode;
            newNode->next = *head;  // Make it circular by pointing to itself
        } else {
            last = *head;
            // Traverse to the last node
            while (last->next != *head) {
                last = last->next;
            }
            last->next = newNode;  // Link the last node to the new node
            newNode->next = *head; // Point the new node to the head, keeping it circular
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

// Deletion at the beginning of the circular linked list
void deleteAtBeginning(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node *temp = *head;
    
    // If there's only one node
    if ((*head)->next == *head) {
        free(*head);
        *head = NULL;
    } else {
        // Traverse to the last node
        struct Node* last = *head;
        while (last->next != *head) {
            last = last->next;
        }
        // Move head to the next node and unlink the first node
        *head = (*head)->next;
        last->next = *head;  // The last node should point to the new head
        free(temp);  // Free the old head node
    }
    
    // Time Complexity: O(1) if the list has only one node, O(n) if more than one node
    // Space Complexity: O(1)
}

// Deletion at the end of the circular linked list
void deleteAtEnd(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node *temp = *head, *last;
    
    // If there's only one node
    if ((*head)->next == *head) {
        free(*head);
        *head = NULL;
        return;
    }
    
    // Traverse to the second last node
    while (temp->next->next != *head) {
        temp = temp->next;
    }
    
    last = temp->next;
    temp->next = *head;  // The second last node's next should point to the head
    free(last);  // Free the last node
    
    // Time Complexity: O(n) (traversing to second last node)
    // Space Complexity: O(1)
}

// Deletion at a specific position in the circular linked list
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
    
    if (temp == NULL || temp->next == *head) {
        printf("Position out of range.\n");
        return;
    }
    
    struct Node* nodeToDelete = temp->next;
    temp->next = temp->next->next;  // Bypass the node to delete
    free(nodeToDelete);  // Free the deleted node
    
    // Time Complexity: O(n) (traversing to the node before the target position)
    // Space Complexity: O(1)
}

// Deletion after a given node in the circular linked list
void deleteAfterNode(struct Node** head, int value) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;
    
    // Find the node with the given value
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
        if (temp == *head) break;  // Break if we've cycled back to the head
    }
    
    if (temp == NULL || temp->next == *head) {
        printf("Node not found or no node to delete after it.\n");
        return;
    }
    
    struct Node* nodeToDelete = temp->next;
    temp->next = temp->next->next;  // Bypass the node to delete
    free(nodeToDelete);  // Free the deleted node
    
    // Time Complexity: O(n) (traversing to the node with the given value)
    // Space Complexity: O(1)
}

int main() {
    struct Node* head = NULL;
    int n, choice, value, position;
    
    // Input the number of elements in the circular linked list
    printf("Enter the number of elements in the circular linked list: ");
    scanf("%d", &n);
    
    // Create the circular linked list
    createCircularList(&head, n);
    
    // Display the circular linked list
    printf("The circular linked list is: ");
    displayCircularList(head);
    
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
                displayCircularList(head);
                break;
            case 2:
                deleteAtEnd(&head);
                printf("List after deletion at end: ");
                displayCircularList(head);
                break;
            case 3:
                printf("Enter the position to delete: ");
                scanf("%d", &position);
                deleteAtPosition(&head, position);
                printf("List after deletion at position: ");
                displayCircularList(head);
                break;
            case 4:
                printf("Enter the value of the node after which you want to delete: ");
                scanf("%d", &value);
                deleteAfterNode(&head, value);
                printf("List after deletion after node with value %d: ", value);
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
