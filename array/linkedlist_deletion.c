#include <stdio.h>
#include <stdlib.h>

// Define the structure for the linked list node
struct Node {
    int data;
    struct Node* next;
};



// Function to create a linked list with user input
void createList(struct Node** head, int n) {
    struct Node* newNode;
    struct Node* temp;
    
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        newNode->next = NULL;
        
        if (*head == NULL) {
            *head = newNode; // First node
        } else {
            temp = *head;
            while (temp->next != NULL) {
                temp = temp->next; // Traverse to the last node
            }
            temp->next = newNode; // Link the new node
        }
    }
}

// Function to display the linked list
void displayList(struct Node* head) {
    struct Node* temp = head;
    if (temp == NULL) {
        printf("The list is empty.\n");
        return;
    }
    
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Deletion at the beginning of the list
void deleteAtBeginning(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }
    
    struct Node* temp = *head;
    *head = (*head)->next; // Move head to the next node
    free(temp); // Free the deleted node
    
    // Time Complexity: O(1)
    // Space Complexity: O(1)
}

// Deletion at the end of the list
void deleteAtEnd(struct Node** head) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }
    
    struct Node* temp = *head;
    if (temp->next == NULL) {
        free(temp); // Only one node in the list
        *head = NULL;
        return;
    }
    
    // Traverse to the second last node
    while (temp->next != NULL && temp->next->next != NULL) {
        temp = temp->next;
    }
    free(temp->next); // Delete the last node
    temp->next = NULL;
    
    // Time Complexity: O(n)
    // Space Complexity: O(1)
}

// Deletion at a specific position in the list
void deleteAtPosition(struct Node** head, int position) {
    if (*head == NULL) {
        printf("The list is empty. Nothing to delete.\n");
        return;
    }
    
    struct Node* temp = *head;
    if (position == 1) {
        *head = temp->next; // Move head to the next node
        free(temp); // Delete the first node
        return;
    }
    
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next; // Traverse to the node before the node to delete
    }
    
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return;
    }
    
    struct Node* next = temp->next->next;
    free(temp->next); // Free the node to be deleted
    temp->next = next; // Link the previous node to the next node
    
    // Time Complexity: O(n)
    // Space Complexity: O(1)
}

// Deletion after a given node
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
    
    struct Node* tempDelete = temp->next;
    temp->next = tempDelete->next; // Link the current node to the node after the next node
    free(tempDelete); // Free the node to be deleted
    
    // Time Complexity: O(n)
    // Space Complexity: O(1)
}

int main() {

    
    struct Node* head = NULL;
    int n, choice, value, position;
    
    // Create the linked list
    printf("Enter the number of elements in the linked list: ");
    scanf("%d", &n);
    createList(&head, n);
    
    // Display the list
    printf("The linked list is: ");
    displayList(head);
    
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
                displayList(head);
                break;
            case 2:
                deleteAtEnd(&head);
                printf("List after deletion at end: ");
                displayList(head);
                break;
            case 3:
                printf("Enter the position to delete: ");
                scanf("%d", &position);
                deleteAtPosition(&head, position);
                printf("List after deletion at position: ");
                displayList(head);
                break;
            case 4:
                printf("Enter the value of the node after which you want to delete: ");
                scanf("%d", &value);
                deleteAfterNode(&head, value);
                printf("List after deletion after node with value %d: ", value);
                displayList(head);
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
