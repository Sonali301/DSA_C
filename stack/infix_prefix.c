#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // For isdigit() and isalpha()

#define MAX 100 // Define a maximum size for the stack

// Stack structure
typedef struct Stack {
    char arr[MAX]; // Array to hold elements
    int top;       // Index of the top element
} Stack;

// Function to initialize the stack
void initialize(Stack *s) {
    s->top = -1; // Set top to -1 indicating stack is empty
}

// Function to check if the stack is empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Function to check if the stack is full
int isFull(Stack *s) {
    return s->top == MAX - 1;
}

// Function to push an element onto the stack
void push(Stack *s, char c) {
    if (isFull(s)) {
        printf("Stack Overflow!\n");
        return;
    }
    s->arr[++(s->top)] = c; // Increment top and add element
}

// Function to pop an element from the stack
char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow!\n");
        return '\0'; // Return null character if stack is empty
    }
    return s->arr[(s->top)--]; // Return the top element and decrement top
}

// Function to get the precedence of an operator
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
            return 0; // For non-operators, return 0
    }
}

// Function to check if a character is an operator
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// Function to reverse a string
void reverse(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to convert an infix expression to prefix
void infixToPrefix(char *infix, char *prefix) {
    Stack stack;
    initialize(&stack); // Initialize the stack

    reverse(infix); // Reverse the infix expression

    int j = 0;
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isalnum(c)) { // If the character is an operand (alphabet or digit)
            prefix[j++] = c; // Add it to the prefix expression
        } else if (c == ')') { // If the character is a closing parenthesis
            push(&stack, c); // Push it onto the stack
        } else if (c == '(') { // If the character is an opening parenthesis
            while (!isEmpty(&stack) && stack.arr[stack.top] != ')') {
                prefix[j++] = pop(&stack); // Pop and add to prefix until a closing parenthesis is found
            }
            pop(&stack); // Remove the closing parenthesis from the stack
        } else if (isOperator(c)) { // If the character is an operator
            while (!isEmpty(&stack) && precedence(stack.arr[stack.top]) >= precedence(c)) {
                prefix[j++] = pop(&stack); // Pop operators with higher or equal precedence
            }
            push(&stack, c); // Push the current operator
        }
    }

    while (!isEmpty(&stack)) { // Pop remaining operators from the stack
        prefix[j++] = pop(&stack);
    }

    prefix[j] = '\0'; // Null-terminate the prefix expression

    reverse(prefix); // Reverse the prefix expression to get the final result
}

int main() {
    char infix[MAX], prefix[MAX];

    printf("Enter the number of characters in the infix expression: ");
    int n;
    scanf("%d", &n);
    getchar(); // Consume the newline character

    printf("Enter the infix expression: ");
    fgets(infix, MAX, stdin);
    infix[strcspn(infix, "\n")] = '\0'; // Remove the newline character

    if (strlen(infix) != n) {
        printf("Error: Number of characters entered does not match the input size.\n");
        return 1;
    }

    infixToPrefix(infix, prefix); // Convert infix to prefix

    printf("Prefix Expression: %s\n", prefix);

    return 0;
}
