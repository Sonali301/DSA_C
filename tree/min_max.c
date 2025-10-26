#include <stdio.h>
#include <stdlib.h>

// Structure for a node in the binary search tree
struct Node {
    int data;  // Data to store in the node
    struct Node *left, *right;  // Pointers to the left and right child nodes
};

// Function to create a new node
struct Node* newNode(int data) {
    struct Node *node = (struct Node*) malloc(sizeof(struct Node));  // Allocate memory for the new node
    node->data = data;  // Assign data to the node
    node->left = node->right = NULL;  // Initialize left and right children as NULL
    return node;  // Return the created node
}

// Function to insert a new node into the BST
struct Node* insert(struct Node *root, int data) {
    if (root == NULL)  // If the tree is empty, create a new node
        return newNode(data);

    if (data < root->data)  // If data is less than root's data, insert it into the left subtree
        root->left = insert(root->left, data);
    else if (data > root->data)  // If data is greater, insert it into the right subtree
        root->right = insert(root->right, data);

    return root;  // Return the root node
}

// Function to find the minimum element in the BST
int findMin(struct Node *root) {
    if (root == NULL) {  // If the tree is empty, return a large negative value
        printf("The tree is empty. No minimum element.\n");
        return -1;
    }

    struct Node *current = root;  // Start from the root node
    while (current->left != NULL)  // Traverse to the leftmost node
        current = current->left;

    return current->data;  // The leftmost node is the minimum
}

// Function to find the maximum element in the BST
int findMax(struct Node *root) {
    if (root == NULL) {  // If the tree is empty, return a large negative value
        printf("The tree is empty. No maximum element.\n");
        return -1;
    }

    struct Node *current = root;  // Start from the root node
    while (current->right != NULL)  // Traverse to the rightmost node
        current = current->right;

    return current->data;  // The rightmost node is the maximum
}

// Function for inorder traversal to display the tree
void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);  // Visit the left subtree
        printf("%d ", root->data);  // Print the data at the root
        inorder(root->right);  // Visit the right subtree
    }
}

// Main function
int main() {
    struct Node *root = NULL;  // Initially, the tree is empty
    int choice, value;

    while (1) {
        // Display the menu
        printf("\nBinary Search Tree Operations:\n");
        printf("1. Insert a node\n");
        printf("2. Find Minimum Element\n");
        printf("3. Find Maximum Element\n");
        printf("4. Inorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);  // Take the user's choice

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);  // Take the value to insert
                root = insert(root, value);  // Insert the value into the tree
                break;

            case 2:
                value = findMin(root);  // Find the minimum element
                if (value != -1)
                    printf("Minimum element is: %d\n", value);
                break;

            case 3:
                value = findMax(root);  // Find the maximum element
                if (value != -1)
                    printf("Maximum element is: %d\n", value);
                break;

            case 4:
                printf("Inorder Traversal: ");
                inorder(root);  // Display the tree in sorted order
                printf("\n");
                break;

            case 5:
                exit(0);  // Exit the program

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;  // Return 0 to indicate successful execution
}
