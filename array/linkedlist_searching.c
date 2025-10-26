#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node in the singly linked list
struct Node {
    int data;          // Data part to store the value of the node
    struct Node* next; // Pointer to the next node in the list
};

// Function to create a singly linked list
void createSinglyLinkedList(struct Node** head, int n) {
    struct Node* newNode, *last;
    *head = NULL; // Initialize the head of the list as NULL
    
    // Create n nodes
    for (int i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node)); // Allocate memory for a new node
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &newNode->data);
        
        newNode->next = NULL; // The next pointer of the new node should be NULL
        
        if (*head == NULL) {
            *head = newNode; // If the list is empty, make the new node the head
        } else {
            last = *head;
            // Traverse to the last node of the list
            while (last->next != NULL) {
                last = last->next;
            }
            last->next = newNode; // Link the last node to the new node
        }
    }
}

// Function to display the singly linked list
void displaySinglyLinkedList(struct Node* head) {
    if (head == NULL) {
        printf("The list is empty.\n");
        return;
    }
    
    struct Node* temp = head;
    printf("Singly Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n"); // End of the list
}

// Function to search for an element in the singly linked list
int searchElement(struct Node* head, int value) {
    struct Node* temp = head;
    int position = 1; // Initialize position to 1 (first node)
    
    // Traverse the list to search for the value
    while (temp != NULL) {
        if (temp->data == value) {
            return position; // Return the position where the value is found
        }
        temp = temp->next;
        position++; // Increment position as we move to the next node
    }
    
    return -1; // Return -1 if the value is not found in the list
}

int main() {
    struct Node* head = NULL;
    int n, searchValue, result;
    
    // Input the number of elements in the singly linked list
    printf("Enter the number of elements in the singly linked list: ");
    scanf("%d", &n);
    
    // Create the singly linked list based on user input
    createSinglyLinkedList(&head, n);
    
    // Display the singly linked list
    displaySinglyLinkedList(head);
    
    // Input the value to search in the list
    printf("Enter the value to search in the list: ");
    scanf("%d", &searchValue);
    
    // Search for the element in the list
    result = searchElement(head, searchValue);
    
    // Print the result of the search
    if (result == -1) {
        printf("Element %d not found in the list.\n", searchValue);
    } else {
        printf("Element %d found at position %d.\n", searchValue, result);
    }
    
    return 0;
}
