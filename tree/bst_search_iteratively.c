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

// Function to search for a value in the BST iteratively
int searchBSTiterative(struct Node* root, int key) {
    while (root != NULL) {           // Traverse the tree until the end
        if (root->data == key) {     // If the key matches the root's data
            return 1;                // Return 1 indicating the key was found
        } else if (key < root->data) { // If the key is less than the root's data
            root = root->left;       // Move to the left child
        } else {                     // If the key is greater than the root's data
            root = root->right;      // Move to the right child
        }
    }
    return 0; // If the key is not found, return 0
}



int main() {
    struct Node* root = NULL; // Initialize the root of the binary tree as NULL
    
    // Create the binary tree
    printf("Start creating the binary tree:\n");
    root = insertNode();
    
    
    // Perform Inorder Traversal
    printf("\nInorder Traversal: ");
    inorderTraversal(root);
    // printf("\n");
    // printf("%d",isBST(root));

    int key;int found;

    // Search for a value in the BST
    printf("Enter the value to search in the BST: ");
    scanf("%d", &key);


    found = searchBSTiterative(root, key); // Search for the key in the BST iterative
    // found = searchBST(root, key); // Search for the key in the BST

    // Output the result of the search
    if (found) {
        printf("Value %d found in the BST.\n", key);
    } else {
        printf("Value %d not found in the BST.\n", key);
    }

 
    
    return 0; // Exit the program
}