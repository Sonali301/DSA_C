#include <stdio.h>
#include <stdlib.h>

#define MAX 100 // Maximum size of the heap

int heap[MAX]; // Array to store heap elements
int size = 0;  // Current size of the heap

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to heapify up after insertion
void heapifyUp(int index) {
    while (index > 0 && heap[index] > heap[(index - 1) / 2]) {
        // Swap the current node with its parent
        swap(&heap[index], &heap[(index - 1) / 2]);
        index = (index - 1) / 2; // Move to the parent node
    }
}

// Function to heapify down after deletion
void heapifyDown(int index) {
    int largest = index; // Initialize largest as root
    int left = 2 * index + 1; // Left child
    int right = 2 * index + 2; // Right child

    // Check if left child exists and is greater than root
    if (left < size && heap[left] > heap[largest]) {
        largest = left;
    }

    // Check if right child exists and is greater than largest so far
    if (right < size && heap[right] > heap[largest]) {
        largest = right;
    }

    // If largest is not the root
    if (largest != index) {
        swap(&heap[index], &heap[largest]);
        heapifyDown(largest); // Recursively heapify the affected sub-tree
    }
}

// Function to insert an element into the heap
void insert(int value) {
    if (size == MAX) {
        printf("Heap is full! Cannot insert more elements.\n");
        return;
    }

    // Insert the new value at the end of the heap
    heap[size] = value;
    size++;

    // Heapify up to maintain the heap property
    heapifyUp(size - 1);
}

// Function to delete the maximum element (root) from the heap
int deleteMax() {
    if (size == 0) {
        printf("Heap is empty! Cannot delete.\n");
        return -1;
    }

    int maxValue = heap[0];

    // Replace root with the last element in the heap
    heap[0] = heap[size - 1];
    size--;

    // Heapify down to maintain the heap property
    heapifyDown(0);

    return maxValue;
}

// Function to display the heap
void displayHeap() {
    if (size == 0) {
        printf("Heap is empty!\n");
        return;
    }

    printf("Priority Queue (Heap): ");
    for (int i = 0; i < size; i++) {
        printf("%d ", heap[i]);
    }
    printf("\n");
}

int main() {
    int choice, value;

    printf("Priority Queue Operations using Heap\n");
    while (1) {
        printf("\nMenu:\n");
        printf("1. Insert\n");
        printf("2. Delete Max\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                value = deleteMax();
                if (value != -1) {
                    printf("Deleted element: %d\n", value);
                }
                break;

            case 3:
                displayHeap();
                break;

            case 4:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
