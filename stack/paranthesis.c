#include <stdio.h>
#include <stdlib.h>

#define MAX 100 // Maximum size of the stack

// Stack structure using array and pointer
typedef struct Stack {
    char *arr;    // Pointer to dynamically allocate array for stack
    int top;      // Index of the top element
    int capacity; // Maximum capacity of the stack
} Stack;

// Function to initialize the stack
void initializeStack(Stack *stack, int size) {
    stack->arr = (char *)malloc(size * sizeof(char)); // Dynamically allocate memory
    stack->top = -1;                                  // Stack is initially empty
    stack->capacity = size;                           // Set the maximum capacity
}

// Function to check if the stack is empty
int isEmpty(Stack *stack) {
    return stack->top == -1; // Stack is empty if top is -1
}

// Function to check if the stack is full
int isFull(Stack *stack) {
    return stack->top == stack->capacity - 1; // Stack is full if top equals capacity - 1
}

// Function to push an element onto the stack
void push(Stack *stack, char value) {
    if (isFull(stack)) { // Check if the stack is full
        printf("Stack Overflow! Cannot push '%c'.\n", value);
        return;
    }
    stack->arr[++stack->top] = value; // Increment top and add value to stack
}

// Function to pop an element from the stack
char pop(Stack *stack) {
    if (isEmpty(stack)) { // Check if the stack is empty
        return -1; // Return -1 if stack is empty
    }
    return stack->arr[stack->top--]; // Return top element and decrement top
}

// Function to check if the parentheses are balanced
int areParenthesesBalanced(char *expr, int length) {
    Stack stack;
    initializeStack(&stack, length); // Initialize the stack with the size of the expression

    // Loop through each character in the expression
    for (int i = 0; i < length; i++) {
        char ch = expr[i]; // Current character

        // Push opening parentheses onto the stack
        if (ch == '(' || ch == '{' || ch == '[') {
            push(&stack, ch);
        }
        // Handle closing parentheses
        else if (ch == ')' || ch == '}' || ch == ']') {
            // If stack is empty, parentheses are unbalanced
            if (isEmpty(&stack)) {
                free(stack.arr); // Free allocated memory
                return 0; // Unbalanced
            }
            char top = pop(&stack); // Pop the top of the stack

            // Check if the top matches the closing parenthesis
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                free(stack.arr); // Free allocated memory
                return 0; // Unbalanced
            }
        }
    }

    // If stack is empty after traversal, parentheses are balanced
    int result = isEmpty(&stack);
    free(stack.arr); // Free allocated memory
    return result;
}

int main() {
    int n;
    char expr[MAX];

    // Input number of characters in the expression
    printf("Enter the number of characters in the expression: ");
    scanf("%d", &n);

    // Input the expression
    printf("Enter the expression: ");
    scanf("%s", expr);

    // Check if the parentheses are balanced
    if (areParenthesesBalanced(expr, n)) {
        printf("The parentheses are balanced.\n");
    } else {
        printf("The parentheses are unbalanced.\n");
    }

    return 0;
}
