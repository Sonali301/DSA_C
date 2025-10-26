#include <stdio.h>

#define MAX 100 // Maximum size of the queue

// Function to insert an element at the k-th position
void insertAtK(int queue[], int* size, int x, int k) {
    if (k < 1 || k > *size + 1) {
        printf("Invalid position! Position should be between 1 and %d.\n", *size + 1);
        return;
    }

    // Shift elements to the right from the k-th position
    for (int i = *size; i >= k - 1; i--) {
        queue[i + 1] = queue[i];
    }

    // Insert the new element at the k-th position
    queue[k - 1] = x;

    // Increase the size of the queue
    (*size)++;
}

int main() {
    int queue[MAX];  // Array to store queue elements
    int size;        // Current size of the queue
    int x, k;        // Element to insert and position

    // Input the current size of the queue
    printf("Enter the number of elements in the queue: ");
    scanf("%d", &size);

    if (size > MAX) {
        printf("Queue size exceeds the maximum limit (%d).\n", MAX);
        return 1;
    }

    // Input the elements of the queue
    printf("Enter the elements of the queue:\n");
    for (int i = 0; i < size; i++) {
        scanf("%d", &queue[i]);
    }

    // Input the new element to insert
    printf("Enter the new element to insert: ");
    scanf("%d", &x);

    // Input the position where the new element should be inserted
    printf("Enter the position (1 to %d) to insert the element: ", size + 1);
    scanf("%d", &k);

    // Insert the element at the k-th position
    insertAtK(queue, &size, x, k);

    // Display the updated queue
    printf("Updated queue:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");

    return 0;
}
