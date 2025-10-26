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
    printf("\n");
    printf("%d",isBST(root));

    
    // Perform Postorder Traversal
    printf("\nPostorder Traversal: ");
    postorderTraversal(root);
    
    return 0; // Exit the program
}
