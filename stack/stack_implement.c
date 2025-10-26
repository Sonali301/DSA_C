#include <stdio.h>
#include <stdlib.h>

// Define the stack structure
struct Stack {
    int *arr;   // Pointer to dynamically allocate the stack array
    int top;    // Index of the top element
    int size;   // Maximum size of the stack
};

// Function to initialize the stack
void initializeStack(struct Stack *stack, int size) {
    stack->size = size;                // Set the maximum size of the stack
    stack->arr = (int *)malloc(size * sizeof(int)); // Allocate memory for the stack array
    stack->top = -1;                   // Initialize top to -1 (stack is empty)
}

// Function to check if the stack is full
int isFull(struct Stack *stack) {
    return stack->top == stack->size - 1; // Stack is full if top index equals size-1
}

// Function to check if the stack is empty
int isEmpty(struct Stack *stack) {
    return stack->top == -1; // Stack is empty if top equals -1
}

// Function to push an element onto the stack
void push(struct Stack *stack, int value) {
    if (isFull(stack)) { // Check if the stack is full
        printf("Stack Overflow! Cannot push %d.\n", value);
        return;
    }
    stack->top++;               // Increment the top index
    stack->arr[stack->top] = value; // Insert the value at the new top index
    printf("%d pushed onto the stack.\n", value);
}

// Function to pop an element from the stack
int pop(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("Stack Underflow! Cannot pop an element.\n");
        return -1; // Return -1 to indicate an error
    }
    int poppedValue = stack->arr[stack->top]; // Retrieve the top element
    stack->top--;                             // Decrement the top index
    printf("%d popped from the stack.\n", poppedValue);
    return poppedValue; // Return the popped value
}

// Function to peek at the top element of the stack
int peek(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("The stack is empty! Cannot peek.\n");
        return -1; // Return -1 to indicate an error
    }
    return stack->arr[stack->top]; // Return the top element without removing it
}

// Function to display all elements in the stack
void display(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("The stack is empty.\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i <= stack->top; i++) { // Traverse from index 0 to the top
        printf("%d ", stack->arr[i]);
    }
    printf("\n");
}

int main() {
    struct Stack *stack = (struct Stack *)malloc(sizeof(struct Stack)); // Allocate memory for stack structure
    int size, choice, value;
    
    // Input the size of the stack
    printf("Enter the size of the stack: ");
    scanf("%d", &size);
    
    // Initialize the stack
    initializeStack(stack, size);
    
    // Menu-driven program for stack operations
    do {
        printf("\nMenu:\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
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
                // Display the stack
                display(stack);
                break;
            case 5:
                // Exit the program
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    
    // Free the allocated memory for the stack
    free(stack->arr); // Free the stack array
    free(stack);      // Free the stack structure
    
    return 0;
}
