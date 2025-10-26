#include <stdio.h>
#include <stdlib.h>

// Define the structure for a node
struct Node {
    int data;          // Data part of the node
    struct Node* next; // Pointer to the next node
};

// Define the structure for the stack
struct Stack {
    struct Node* top;  // Pointer to the top node of the stack
    int size;          // Maximum size of the stack (for full check simulation)
    int count;         // Current number of elements in the stack
};

// Function to initialize the stack
void initializeStack(struct Stack* stack, int size) {
    stack->top = NULL;  // Set the top to NULL initially (empty stack)
    stack->size = size; // Set the maximum size of the stack
    stack->count = 0;   // Initialize the current element count to 0
}

// Function to check if the stack is empty
int isEmpty(struct Stack* stack) {
    return stack->top == NULL; // If the top is NULL, the stack is empty
}

// Function to check if the stack is full (simulated with memory check)
int isFull(struct Stack* stack) {
    return stack->count == stack->size; // Stack is full if count equals size
}

// Function to push an element onto the stack
void push(struct Stack* stack, int value) {
    if (isFull(stack)) {
        printf("Stack Overflow! Cannot push %d. Stack is full.\n", value);
        return;
    }

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node)); // Create a new node
    if (newNode == NULL) {
        printf("Memory Allocation Failed! Stack is full.\n");
        return;
    }

    newNode->data = value;  // Set the data for the new node
    newNode->next = stack->top;  // Point the new node's next to the current top
    stack->top = newNode;  // Set the new node as the top of the stack
    stack->count++;  // Increment the count of elements in the stack

    printf("%d pushed onto the stack.\n", value);
}

// Function to pop an element from the stack
int pop(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow! Cannot pop. Stack is empty.\n");
        return -1; // Return -1 to indicate error (empty stack)
    }

    struct Node* temp = stack->top; // Store the current top node
    int poppedValue = temp->data; // Get the data from the top node
    stack->top = stack->top->next; // Move the top to the next node
    free(temp);  // Free the memory of the popped node
    stack->count--; // Decrement the count

    printf("%d popped from the stack.\n", poppedValue);
    return poppedValue; // Return the popped value
}

// Function to peek the top element of the stack
int peek(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty! No element to peek.\n");
        return -1; // Return -1 to indicate empty stack
    }
    return stack->top->data; // Return the data of the top node
}

// Function to get the element at the top of the stack
int atTop(struct Stack* stack) {
    return peek(stack); // Same as peek function
}

// Function to get the element at the bottom of the stack
int atBottom(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty! No bottom element.\n");
        return -1; // Return -1 if the stack is empty
    }

    struct Node* current = stack->top;
    while (current->next != NULL) { // Traverse to the last node (bottom)
        current = current->next;
    }
    return current->data; // Return the data at the bottom node
}

// Function to display all elements of the stack
void display(struct Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty.\n");
        return;
    }

    struct Node* current = stack->top; // Start from the top
    printf("Stack elements: ");
    while (current != NULL) {
        printf("%d ", current->data); // Print the data at the current node
        current = current->next;  // Move to the next node
    }
    printf("\n");
}

int main() {
    struct Stack* stack = (struct Stack*)malloc(sizeof(struct Stack)); // Allocate memory for the stack
    int size, value, choice;

    // Input the size of the stack
    printf("Enter the size of the stack: ");
    scanf("%d", &size);

    // Initialize the stack with the user-defined size
    initializeStack(stack, size);

    // Input the number of elements to push initially
    printf("Enter the number of elements to push onto the stack (<= size): ");
    int numElements;
    scanf("%d", &numElements);

    if (numElements > size) {
        printf("Error: Number of elements exceeds stack size.\n");
        return 1;
    }

    // Push the initial elements onto the stack
    printf("Enter %d elements: ", numElements);
    for (int i = 0; i < numElements; i++) {
        scanf("%d", &value);
        push(stack, value);
    }

    // Menu-driven program for stack operations
    do {
        printf("\nMenu:\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. At Top\n5. At Bottom\n6. Display\n7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Push operation
                printf("Enter the value to push: ");
                scanf("%d", &value);
                push(stack, value);
                break;
            case 2:
                // Pop operation
                pop(stack);
                break;
            case 3:
                // Peek operation
                value = peek(stack);
                if (value != -1) {
                    printf("Top element is: %d\n", value);
                }
                break;
            case 4:
                // At Top operation
                value = atTop(stack);
                if (value != -1) {
                    printf("At Top: %d\n", value);
                }
                break;
            case 5:
                // At Bottom operation
                value = atBottom(stack);
                if (value != -1) {
                    printf("At Bottom: %d\n", value);
                }
                break;
            case 6:
                // Display operation
                display(stack);
                break;
            case 7:
                // Exit the program
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);

    // Free the allocated memory for the stack
    free(stack);

    return 0;
}


// Push Operation: 
// 𝑂
// (
// 1
// )
// O(1) (only the new node is added to the top)
// Pop Operation: 
// 𝑂
// (
// 1
// )
// O(1) (only the top node is removed)
// Peek Operation: 
// 𝑂
// (
// 1
// )
// O(1)
// At Top Operation: 
// 𝑂
// (
// 1
// )
// O(1)
// At Bottom Operation: 
// 𝑂
// (
// 𝑛
// )
// O(n), where 
// 𝑛
// n is the number of elements in the stack (we must traverse all nodes)
// Display Operation: 
// 𝑂
// (
// 𝑛
// )
// O(n)
// Space Complexity:
// 𝑂
// (
// 𝑛
// )
// O(n) for the linked list storage (where 
// 𝑛
// n is the number of elements in the stack).