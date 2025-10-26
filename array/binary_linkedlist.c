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

// Function to convert the linked list into an array
void linkedListToArray(struct Node* head, int* arr, int n) {
    struct Node* temp = head;
    int i = 0;
    while (temp != NULL && i < n) {
        arr[i] = temp->data;
        temp = temp->next;
        i++;
    }
}

// Binary search function on an array
int binarySearch(int arr[], int left, int right, int key) {
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        // Check if key is present at mid
        if (arr[mid] == key) {
            return mid; // Return index of the element found
        }
        
        // If key is greater, ignore the left half
        if (arr[mid] < key) {
            left = mid + 1;
        }
        // If key is smaller, ignore the right half
        else {
            right = mid - 1;
        }
    }
    
    return -1; // Return -1 if the element is not found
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
    
    // Convert the linked list to an array
    int arr[n];
    linkedListToArray(head, arr, n);
    
    // Sort the array (required for binary search)
    // In real use cases, the linked list should already be sorted
    // Here we sort for demonstration purposes
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    
    // Display the sorted array
    printf("Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    // Input the value to search in the list
    printf("Enter the value to search in the list: ");
    scanf("%d", &searchValue);
    
    // Perform binary search on the array
    result = binarySearch(arr, 0, n - 1, searchValue);
    
    // Print the result of the binary search
    if (result == -1) {
        printf("Element %d not found in the list.\n", searchValue);
    } else {
        printf("Element %d found at index %d in the sorted array.\n", searchValue, result);
    }
    
    return 0;
}
