#include <stdio.h>
#include <stdlib.h>

// Define the structure for a binary tree node
struct Node {
    int data;                 // Data stored in the node
    struct Node *left;        // Pointer to the left child
    struct Node *right;       // Pointer to the right child
};

// Function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node)); // Allocate memory for a new node
    newNode->data = value;    // Set the data for the node
    newNode->left = NULL;     // Initialize the left child as NULL
    newNode->right = NULL;    // Initialize the right child as NULL
    return newNode;           // Return the created node
}

// Function to insert a node into the binary tree
struct Node* insertNode() {
    int value, hasLeft, hasRight;
    
    // Input the value for the current node
    printf("Enter node value: ");
    scanf("%d", &value);
    
    struct Node* root = createNode(value); // Create a new node with the input value
    
    // Ask the user if the node has a left child
    printf("Does node %d have a left child? (1 for Yes / 0 for No): ", value);
    scanf("%d", &hasLeft);
    if (hasLeft) {
        printf("Creating left child of %d...\n", value);
        root->left = insertNode(); // Recursively create the left subtree
    }
    
    // Ask the user if the node has a right child
    printf("Does node %d have a right child? (1 for Yes / 0 for No): ", value);
    scanf("%d", &hasRight);
    if (hasRight) {
        printf("Creating right child of %d...\n", value);
        root->right = insertNode(); // Recursively create the right subtree
    }
    
    return root; // Return the root of the tree
}

// Preorder Traversal (Root, Left, Right)
void preorderTraversal(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);      // Visit the root node
        preorderTraversal(root->left); // Recursively traverse the left subtree
        preorderTraversal(root->right);// Recursively traverse the right subtree
    }
}

// Inorder Traversal (Left, Root, Right)
void inorderTraversal(struct Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);  // Recursively traverse the left subtree
        printf("%d ", root->data);     // Visit the root node
        inorderTraversal(root->right); // Recursively traverse the right subtree
    }
}

int isBST(struct Node* root){
    static struct Node *prev = NULL;
    if(root!=NULL){
        if(!isBST(root->left)){
            return 0;
        }
        if(prev!=NULL && root->data <= prev->data){
            return 0;
        }
        prev = root;
        return isBST(root->right);
    }
    else{
        return 1;
    }
}

// Postorder Traversal (Left, Right, Root)
void postorderTraversal(struct Node* root) {
    if (root != NULL) {
        postorderTraversal(root->left);  // Recursively traverse the left subtree
        postorderTraversal(root->right); // Recursively traverse the right subtree
        printf("%d ", root->data);       // Visit the root node
    }
}

// Function to search for a value in the BST
int searchBST(struct Node* root, int key) {
    if (root == NULL) {              // If the tree is empty or the key is not found
        return 0;                    // Return 0 indicating the key was not found
    }
    if (root->data == key) {         // If the key matches the root's data
        return 1;                    // Return 1 indicating the key was found
    }
    if (key < root->data) {          // If the key is less than the root's data
        return searchBST(root->left, key); // Recursively search in the left subtree
    }
    return searchBST(root->right, key); // Recursively search in the right subtree
}


int main() {
    struct Node* root = NULL; // Initialize the root of the binary tree as NULL
    
    // Create the binary tree
    printf("Start creating the binary tree:\n");
    root = insertNode();
    
    // // Perform Preorder Traversal
    // printf("\nPreorder Traversal: ");
    // preorderTraversal(root);
    
    // Perform Inorder Traversal
    printf("\nInorder Traversal: ");
    inorderTraversal(root);
    printf("\n");
    printf("%d",isBST(root));

    int key;int found;

    // Search for a value in the BST
    printf("Enter the value to search in the BST: ");
    scanf("%d", &key);

    found = searchBST(root, key); // Search for the key in the BST

    // Output the result of the search
    if (found) {
        printf("Value %d found in the BST.\n", key);
    } else {
        printf("Value %d not found in the BST.\n", key);
    }

    
    // // Perform Postorder Traversal
    // printf("\nPostorder Traversal: ");
    // postorderTraversal(root);
    
    return 0; // Exit the program
}


// Explanation of the Code
// Node Structure:

// Each node contains:
// An integer data field to store the value.
// Two pointers: one for the left child and another for the right child.
// Node Creation:

// createNode dynamically allocates memory for a new node and initializes its fields.
// Insertion:

// insertNode inserts a value into the BST, maintaining its properties:
// Values smaller than the root go to the left subtree.
// Values larger than the root go to the right subtree.
// Inorder Traversal:

// inorderTraversal traverses the BST in sorted order:
// Visits the left subtree, prints the root, and then visits the right subtree.
// Search:

// searchBST checks if a value exists in the BST:
// Traverses left or right depending on whether the value is smaller or larger than the root's data.
// Dynamic Input:

// The user provides the number of nodes and their values to construct the BST.
// Search Result:

// Outputs whether the searched value is found in the tree or not.
// Time Complexity Analysis
// Insertion:

// Traverses the height of the tree to find the correct position.
// Best Case (Balanced Tree): 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn).
// Worst Case (Skewed Tree): 
// 𝑂
// (
// 𝑛
// )
// O(n).
// Inorder Traversal:

// Visits each node exactly once.
// Time Complexity: 
// 𝑂
// (
// 𝑛
// )
// O(n).
// Search:

// Traverses the height of the tree to find the value.
// Best Case (Balanced Tree): 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn).
// Worst Case (Skewed Tree): 
// 𝑂
// (
// 𝑛
// )
// O(n).
// Space Complexity:

// Recursion stack may grow up to the height of the tree.
// Balanced Tree: 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn).
// Skewed Tree: 
// 𝑂
// (
// 𝑛
// )
// O(n).