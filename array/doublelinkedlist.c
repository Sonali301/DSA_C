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

int main() {
    struct Node* head = NULL;
    int n;
    
    // Input the number of elements in the doubly linked list
    printf("Enter the number of elements in the doubly linked list: ");
    scanf("%d", &n);
    
    // Create the doubly linked list based on user input
    createDoublyLinkedList(&head, n);
    
    // Display the doubly linked list
    displayDoublyLinkedList(head);
    
    return 0;
}
