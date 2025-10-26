#include <stdio.h>
#include <stdlib.h>

// Define the structure for the stack
struct Stack {
    int *arr;   // Pointer to dynamically allocate the array for the stack
    int top;    // Index of the top element in the stack
    int size;   // Maximum size of the stack
};

// Function to initialize the stack
void initializeStack(struct Stack *stack, int size) {
    stack->size = size;                // Set the maximum size of the stack
    stack->arr = (int *)malloc(size * sizeof(int)); // Allocate memory for the stack array
    stack->top = -1;                   // Initialize the stack as empty
}

// Function to check if the stack is full
int isFull(struct Stack *stack) {
    return stack->top == stack->size - 1; // Return 1 if top index equals size - 1
}

// Function to check if the stack is empty
int isEmpty(struct Stack *stack) {
    return stack->top == -1; // Return 1 if the top is -1
}

// Function to push an element onto the stack
void push(struct Stack *stack, int value) {
    if (isFull(stack)) { // Check if the stack is full
        printf("Stack Overflow! Cannot push %d.\n", value);
        return;
    }
    stack->top++;              // Increment the top index
    stack->arr[stack->top] = value; // Add the value at the top position
    printf("%d pushed onto the stack.\n", value);
}

// Function to pop an element from the stack
int pop(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("Stack Underflow! Cannot pop an element.\n");
        return -1; // Return -1 to indicate an error
    }
    int poppedValue = stack->arr[stack->top]; // Get the topmost element
    stack->top--;                             // Decrement the top index
    printf("%d popped from the stack.\n", poppedValue);
    return poppedValue; // Return the popped value
}

// Function to peek the top element of the stack
int peek(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("Stack is empty! No element to peek.\n");
        return -1; // Return -1 to indicate an error
    }
    return stack->arr[stack->top]; // Return the value at the top of the stack
}

// Function to display all elements of the stack
void display(struct Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        printf("The stack is empty.\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i <= stack->top; i++) { // Loop through elements from bottom to top
        printf("%d ", stack->arr[i]);
    }
    printf("\n");
}

int main() {
    struct Stack *stack = (struct Stack *)malloc(sizeof(struct Stack)); // Dynamically allocate memory for the stack
    int size, value, choice, numElements;

    // Input the size of the stack
    printf("Enter the size of the stack: ");
    scanf("%d", &size);

    // Initialize the stack
    initializeStack(stack, size);

    // Input the number of initial elements
    printf("Enter the number of elements to push initially (<= size): ");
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
                // Display operation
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

    // Free the allocated memory
    free(stack->arr); // Free the array memory
    free(stack);      // Free the structure memory

    return 0;
}
