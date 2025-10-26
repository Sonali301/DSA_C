#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in the circular linked list
struct Node {
    int data;          // Data part to store the value of the node
    struct Node* next; // Pointer to the next node in the list
};

// Function to create a circular linked list
void createCircularLinkedList(struct Node** head, int n) {
    struct Node *newNode, *last;
    *head = NULL; // Initialize the head of the list as NULL
    
    // Create n nodes
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node)); // Allocate memory for a new node
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        
        newNode->next = *head; // Initially point to head (if first node) or the next node
        
        if (*head == NULL) {
            *head = newNode; // If the list is empty, make the new node the head
        } else {
            last = *head;
            // Traverse to the last node
            while (last->next != *head) {
                last = last->next;
            }
            last->next = newNode; // Link the last node to the new node
        }
    }
}

// Function to display the circular linked list
void displayCircularLinkedList(struct Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }
    
    struct Node* temp = head;
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head); // Loop until we reach the head again
    printf("(head)\n");
}

// Function to search for an element in the circular linked list
int searchElement(struct Node* head, int value) {
    if (head == NULL) {
        return -1; // Return -1 if the list is empty
    }
    
    struct Node* temp = head;
    do {
        if (temp->data == value) {
            return 1; // Return 1 if the value is found
        }
        temp = temp->next;
    } while (temp != head); // Loop until we come back to the head
    
    return -1; // Return -1 if the value is not found
}

int main() {
    struct Node* head = NULL;
    int n, searchValue, result;
    
    // Input the number of elements in the circular linked list
    printf("Enter the number of elements in the circular linked list: ");
    scanf("%d", &n);
    
    // Create the circular linked list based on user input
    createCircularLinkedList(&head, n);
    
    // Display the circular linked list
    displayCircularLinkedList(head);
    
    // Input the value to search in the list
    printf("Enter the value to search in the list: ");
    scanf("%d", &searchValue);
    
    // Search for the element in the circular linked list
    result = searchElement(head, searchValue);
    
    // Print the result of the search
    if (result == -1) {
        printf("Element %d not found in the list.\n", searchValue);
    } else {
        printf("Element %d found in the circular linked list.\n", searchValue);
    }
    
    return 0;
}
