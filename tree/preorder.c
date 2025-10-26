// #include <stdio.h>
// #include <stdlib.h>

// // Structure to represent a node in the binary tree
// struct Node {
//     int data;               // Data value of the node
//     struct Node *left;      // Pointer to the left child
//     struct Node *right;     // Pointer to the right child
// };

// // Function to create a new node
// struct Node* createNode(int data) {
//     // Dynamically allocate memory for a new node
//     struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
//     newNode->data = data;  // Assign data to the node
//     newNode->left = NULL;  // Initialize left child to NULL
//     newNode->right = NULL; // Initialize right child to NULL
//     return newNode;        // Return the created node
// }

// // Function to build a binary tree from user input
// struct Node* buildTree() {
//     int data;
//     printf("Enter data (-1 for no node): ");
//     scanf("%d", &data);

//     // Base case: If the input is -1, return NULL (no node)
//     if (data == -1) {
//         return NULL;
//     }

//     // Create a new node with the input data
//     struct Node *root = createNode(data);

//     // Recursively build the left subtree
//     printf("Enter left child of %d:\n", data);
//     root->left = buildTree();

//     // Recursively build the right subtree
//     printf("Enter right child of %d:\n", data);
//     root->right = buildTree();

//     return root; // Return the constructed subtree root
// }

// // Function for Preorder Traversal (Root, Left, Right)
// void preorderTraversal(struct Node *root) {
//     if (root == NULL) { // Base condition: If node is NULL, return
//         return;
//     }
//     printf("%d ", root->data);   // Process the root node
//     preorderTraversal(root->left);  // Traverse the left subtree
//     preorderTraversal(root->right); // Traverse the right subtree
// }

// // Function for Postorder Traversal (Left, Right, Root)
// void postorderTraversal(struct Node *root) {
//     if (root == NULL) { // Base condition: If node is NULL, return
//         return;
//     }
//     postorderTraversal(root->left);  // Traverse the left subtree
//     postorderTraversal(root->right); // Traverse the right subtree
//     printf("%d ", root->data);   // Process the root node
// }

// int main() {
//     // Build the binary tree from user input
//     printf("Build the binary tree:\n");
//     struct Node *root = buildTree();

//     // Perform Preorder Traversal
//     printf("\nPreorder Traversal: ");
//     preorderTraversal(root);

//     // Perform Postorder Traversal
//     printf("\nPostorder Traversal: ");
//     postorderTraversal(root);

//     // Freeing dynamically allocated memory (optional)
//     // Implement a tree-deletion function for freeing memory if required

//     return 0;
// }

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

// Postorder Traversal (Left, Right, Root)
void postorderTraversal(struct Node* root) {
    if (root != NULL) {
        postorderTraversal(root->left);  // Recursively traverse the left subtree
        postorderTraversal(root->right); // Recursively traverse the right subtree
        printf("%d ", root->data);       // Visit the root node
    }
}

int main() {
    struct Node* root = NULL; // Initialize the root of the binary tree as NULL
    
    // Create the binary tree
    printf("Start creating the binary tree:\n");
    root = insertNode();
    
    // Perform Preorder Traversal
    printf("\nPreorder Traversal: ");
    preorderTraversal(root);
    
    // Perform Inorder Traversal
    printf("\nInorder Traversal: ");
    inorderTraversal(root);
    
    // Perform Postorder Traversal
    printf("\nPostorder Traversal: ");
    postorderTraversal(root);
    
    return 0; // Exit the program
}




// How the Code Works
// Node Definition:

// Each node in the binary tree contains a data field and pointers to its left and right children.
// Node Creation:

// The createNode function dynamically allocates memory for a new node and initializes it with a value.
// Tree Construction:

// The insertNode function recursively builds the binary tree. The user is asked whether a node has left or right children, and based on the input, the corresponding subtrees are constructed.
// Tree Traversals:

// Preorder Traversal:
// Visit the root node first, then traverse the left subtree, and finally the right subtree.
// Inorder Traversal:
// Traverse the left subtree first, then visit the root node, and finally traverse the right subtree.
// Postorder Traversal:
// Traverse the left subtree first, then the right subtree, and finally visit the root node.
// User Input:

// The user provides the values for the nodes and specifies whether a node has left and/or right children.
// Time Complexity Analysis
// Tree Construction:

// Each node is created once and connected to the tree.
// Time Complexity: 
// 𝑂
// (
// 𝑛
// )
// O(n), where 
// 𝑛
// n is the number of nodes in the tree.
// Tree Traversals:

// Each traversal visits every node exactly once.
// Time Complexity: 
// 𝑂
// (
// 𝑛
// )
// O(n).
// Space Complexity:

// In the worst case, the recursion stack may grow up to the height of the tree.
// For a balanced tree: 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn).
// For a skewed tree: 
// 𝑂
// (
// 𝑛
// )
// O(n).
