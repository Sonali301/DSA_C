#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100  // Define maximum size of the stack

// Declare stack and its top pointer
char stack[MAX][MAX];  // Stack of strings to hold intermediate infix expressions
int top = -1;

// Function to push an element to the stack
void push(char* str) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    strcpy(stack[top], str);  // Copy the string onto the stack
}

// Function to pop an element from the stack
char* pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return NULL;  // Return NULL if the stack is empty
    }
    return stack[top--];
}

// Function to convert prefix expression to infix expression
void prefixToInfix(char* prefix, char* infix) {
    int i = strlen(prefix) - 1;  // Start from the right of the prefix expression
    char currentChar;
    char temp1[MAX], temp2[MAX];

    // Traverse the prefix expression from right to left
    while (i >= 0) {
        currentChar = prefix[i--];

        // If the character is an operand, push it onto the stack
        if (isalnum(currentChar)) {
            char operand[2] = {currentChar, '\0'};  // Create a string with the operand
            push(operand);
        }
        // If the character is an operator, pop two operands, form the infix expression, and push it back
        else if (currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/' || currentChar == '^') {
            char* operand1 = pop();  // Pop the first operand
            char* operand2 = pop();  // Pop the second operand

            // Form the infix expression with parentheses
            sprintf(temp1, "(%s%c%s)", operand1, currentChar, operand2);

            // Push the resulting expression back to the stack
            push(temp1);
        }
    }

    // The final infix expression will be the last element in the stack
    strcpy(infix, pop());
}

int main() {
    char prefix[MAX], infix[MAX];

    // Take input from the user
    printf("Enter a prefix expression: ");
    scanf("%s", prefix);

    // Convert prefix expression to infix
    prefixToInfix(prefix, infix);

    // Display the infix expression
    printf("The infix expression is: %s\n", infix);

    return 0;
}
