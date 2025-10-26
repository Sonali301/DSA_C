#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100 // Maximum size of the stack and input expression

// Structure to represent a stack
struct Stack {
    char array[MAX]; // Array to store stack elements
    int top;         // Top pointer of the stack
};

typedef struct Stack* StackPtr;

// Function to create a stack
StackPtr createStack() {
    StackPtr stack = (StackPtr)malloc(sizeof(struct Stack));
    stack->top = -1; // Initialize stack as empty
    return stack;
}

// Function to check if the stack is empty
int isEmpty(StackPtr stack) {
    return stack->top == -1;
}

// Function to push an element onto the stack
void push(StackPtr stack, char element) {
    if (stack->top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    stack->array[++(stack->top)] = element;
}

// Function to pop an element from the stack
char pop(StackPtr stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return '\0';
    }
    return stack->array[(stack->top)--];
}

// Function to peek the top element of the stack
char peek(StackPtr stack) {
    if (isEmpty(stack))
        return '\0';
    return stack->array[stack->top];
}

// Function to check if a character is an operator
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// Function to determine precedence of operators
int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

// Function to reverse a string
void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to convert infix to prefix
void infixToPrefix(char* infix, char* prefix) {
    StackPtr stack = createStack(); // Create a stack
    reverseString(infix);          // Reverse the infix expression

    int i, k = 0;
    for (i = 0; infix[i] != '\0'; i++) {
        // If character is an operand, add it to prefix
        if (isalnum(infix[i])) {
            prefix[k++] = infix[i];
        }
        // If character is '(', push it onto the stack
        else if (infix[i] == ')') {
            push(stack, infix[i]);
        }
        // If character is ')', pop and add to prefix until '(' is encountered
        else if (infix[i] == '(') {
            while (!isEmpty(stack) && peek(stack) != ')') {
                prefix[k++] = pop(stack);
            }
            pop(stack); // Pop the '(' from the stack
        }
        // If character is an operator
        else if (isOperator(infix[i])) {
            while (!isEmpty(stack) && precedence(peek(stack)) >= precedence(infix[i])) {
                prefix[k++] = pop(stack);
            }
            push(stack, infix[i]);
        }
    }

    // Pop remaining operators from the stack
    while (!isEmpty(stack)) {
        prefix[k++] = pop(stack);
    }

    prefix[k] = '\0';           // Null-terminate the prefix expression
    reverseString(prefix);      // Reverse the prefix expression to get the correct result
    free(stack);                // Free the allocated memory for stack
}

int main() {
    char infix[MAX], prefix[MAX];

    // Take input from the user
    printf("Enter an infix expression: ");
    scanf("%s", infix);

    // Convert infix to prefix
    infixToPrefix(infix, prefix);

    // Print the resulting prefix expression
    printf("Prefix expression: %s\n", prefix);

    return 0;
}
