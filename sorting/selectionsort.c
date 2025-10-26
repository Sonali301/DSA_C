#include <stdio.h>
#include <stdlib.h>

// Function to implement Selection Sort with early exit if the array is already sorted
void selectionSort(int arr[], int n) {
    // Loop through each element except the last one
    for (int i = 0; i < n-1; i++) {
        // Assume the minimum element is at the current position
        int minIdx = i;

        // Loop through the remaining unsorted part of the array
        for (int j = i + 1; j < n; j++) {
            // If a smaller element is found, update the index of the minimum element
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        // If the minimum element is not already at the current position, swap them
        if (minIdx != i) {
            int temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

// Function to display the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int n;

    // Prompt the user to enter the number of elements
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    // Dynamically allocate memory for the array
    int *arr = (int *)malloc(n * sizeof(int));

    // Input array elements from the user
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Check if the array is already sorted before performing the sort
    int alreadySorted = 1;  // Flag to track if the array is sorted
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i-1]) {
            alreadySorted = 0;  // If any element is smaller than the previous one, it's not sorted
            break;
        }
    }

    // If the array is not sorted, perform the selection sort
    if (!alreadySorted) {
        selectionSort(arr, n);  // Perform Selection Sort
        printf("Sorted array: ");
        printArray(arr, n);  // Display the sorted array
    } else {
        printf("The array is already sorted.\n");
    }
    
    free(arr);
    return 0;
}
