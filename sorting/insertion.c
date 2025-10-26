#include <stdio.h>
#include <stdlib.h>


// Function to implement Insertion Sort with early exit if the array is already sorted
void insertionSort(int arr[], int n) {
    // Loop through each element starting from the second element (index 1)
    for (int i = 1; i < n; i++) {
        int key = arr[i];  // The current element to be inserted in the sorted part of the array
        int j = i - 1;

        // Compare the key with the elements of the sorted part of the array
        // Move elements of arr[0..i-1] that are greater than the key to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];  // Move the element forward
            j = j - 1;  // Move to the previous element
        }

        // Insert the key at its correct position
        arr[j + 1] = key;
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

    // If the array is not sorted, perform the insertion sort
    if (!alreadySorted) {
        insertionSort(arr, n);  // Perform Insertion Sort
        printf("Sorted array: ");
        printArray(arr, n);  // Display the sorted array
    } else {
        printf("The array is already sorted.\n");
    }


    // Free dynamically allocated memory
    free(arr);

    return 0;
}

// Time Complexity:
// Best Case: 
// 𝑂
// (
// 𝑛
// )
// O(n) when the array is already sorted. The algorithm will only perform a single pass through the array without any swaps.
// Worst Case: 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  ) when the array is sorted in reverse order, and every element needs to be compared with all the previously sorted elements.
// Average Case: 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  ) because, on average, each element will need to be compared and shifted through about half of the already sorted elements.