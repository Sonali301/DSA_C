#include <stdio.h>
#include <stdlib.h>

// Structure for a node in the binary search tree
struct Node {
    int data;  // Data to store
    struct Node *left, *right;  // Pointers to the left and right child nodes
};

// Function to create a new node with the given data
struct Node* newNode(int data) {
    struct Node *node = (struct Node*) malloc(sizeof(struct Node));  // Allocate memory for the new node
    node->data = data;  // Set the data of the node
    node->left = node->right = NULL;  // Initially set left and right children to NULL
    return node;  // Return the newly created node
}

// Function to insert a new node into the binary search tree
struct Node* insert(struct Node *root, int data) {
    if (root == NULL)  // If the tree is empty, create a new node
        return newNode(data);

    if (data < root->data)  // If the data is smaller than the current node's data, insert it in the left subtree
        root->left = insert(root->left, data);
    else if (data > root->data)  // If the data is greater, insert it in the right subtree
        root->right = insert(root->right, data);

    return root;  // Return the root of the modified subtree
}

// Function to find the minimum value node in a given tree
struct Node* minValueNode(struct Node *node) {
    struct Node* current = node;

    // Loop down to find the leftmost leaf node (minimum value)
    while (current && current->left != NULL)
        current = current->left;

    return current;  // Return the minimum value node
}

// Function to delete a node in the binary search tree
struct Node* deleteNode(struct Node *root, int key) {
    if (root == NULL)  // If the tree is empty, return NULL
        return root;

    // If the key to be deleted is smaller than the root's data, it lies in the left subtree
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    // If the key to be deleted is larger than the root's data, it lies in the right subtree
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {  // If the key is the same as the root's data, it's the node to be deleted
        // Node with only one child or no child
        if (root->left == NULL) {
            struct Node *temp = root->right;  // Store the right child
            free(root);  // Free the current node
            return temp;  // Return the right child
        }
        else if (root->right == NULL) {
            struct Node *temp = root->left;  // Store the left child
            free(root);  // Free the current node
            return temp;  // Return the left child
        }

        // Node with two children: Get the inorder successor (smallest in the right subtree)
        struct Node *temp = minValueNode(root->right);

        // Copy the inorder successor's content to this node
        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data);
    }

    return root;  // Return the root of the modified subtree
}

// Function to do an inorder traversal of the BST (Left, Root, Right)
void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);  // Visit left subtree
        printf("%d ", root->data);  // Visit the root
        inorder(root->right);  // Visit right subtree
    }
}

// Main function
int main() {
    struct Node *root = NULL;  // Initially, the tree is empty
    int choice, value;

    while (1) {
        // Display the menu for user
        printf("\nBinary Search Tree Operations:\n");
        printf("1. Insert a node\n");
        printf("2. Delete a node\n");
        printf("3. Inorder Traversal\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);  // Take the user's choice

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);  // Take the value to insert
                root = insert(root, value);  // Insert the value into the tree
                break;

            case 2:
                printf("Enter the value to delete: ");
                scanf("%d", &value);  // Take the value to delete
                root = deleteNode(root, value);  // Delete the value from the tree
                break;

            case 3:
                printf("Inorder Traversal: ");
                inorder(root);  // Display the inorder traversal of the tree
                printf("\n");
                break;

            case 4:
                exit(0);  // Exit the program

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;  // Return 0 to indicate successful execution
}
