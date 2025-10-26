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
    
    // If the list is empty, initialize the head as NULL
    *head = NULL;
    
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

int main() {
    struct Node* head = NULL;
    int n;
    
    // Input the number of elements in the circular linked list
    printf("Enter the number of elements in the circular linked list: ");
    scanf("%d", &n);
    
    // Create the circular linked list with user input
    createCircularList(&head, n);
    
    // Display the circular linked list
    displayCircularList(head);
    
    return 0;
}
