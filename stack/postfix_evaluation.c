#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX 100  // Define maximum size of the stack

// Declare stack and its top pointer
float stack[MAX];
int top = -1;

// Function to push an element to the stack
void push(float num) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = num;
}

// Function to pop an element from the stack
float pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return -1;  // Return -1 if stack is empty
    }
    return stack[top--];
}

// Function to perform postfix evaluation
float evaluatePostfix(char* postfix) {
    int i = 0;
    float operand1, operand2, result;
    char currentChar;

    // Traverse through the postfix expression
    while ((currentChar = postfix[i++]) != '\0') {
        // If the character is an operand (digit), push it to the stack
        if (isdigit(currentChar)) {
            push(currentChar - '0');  // Convert char to int and push
        }
        // If the character is an operator, pop two operands, perform the operation, and push the result
        else if (currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/' || currentChar == '^') {
            operand2 = pop();  // Pop the second operand
            operand1 = pop();  // Pop the first operand

            // Perform the operation based on the operator
            switch (currentChar) {
                case '+': result = operand1 + operand2; break;
                case '-': result = operand1 - operand2; break;
                case '*': result = operand1 * operand2; break;
                case '/': result = operand1 / operand2; break;
                case '^': result = pow(operand1, operand2); break;
                default: result = 0; break;
            }

            // Push the result back onto the stack
            push(result);
        }
    }

    // The result will be the last value remaining in the stack
    return pop();
}

int main() {
    char postfix[MAX];

    // Take input from the user
    printf("Enter a postfix expression: ");
    scanf("%s", postfix);

    // Evaluate the postfix expression
    float result = evaluatePostfix(postfix);

    // Display the result
    printf("The result of the postfix evaluation is: %.2f\n", result);

    return 0;
}
