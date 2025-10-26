// #include <stdio.h>


// // Function to implement Bubble Sort
// void bubbleSort(int arr[], int n) {
//     // Outer loop to go through each element of the array
//     for (int i = 0; i < n-1; i++) {
//         // Inner loop to perform comparisons and swapping in the unsorted portion of the array
//         for (int j = 0; j < n-i-1; j++) {
//             // If the current element is greater than the next element, swap them
//             if (arr[j] > arr[j+1]) {
//                 // Swap arr[j] and arr[j+1]
//                 int temp = arr[j];
//                 arr[j] = arr[j+1];
//                 arr[j+1] = temp;
//             }
//         }
//     }
// }

// // Function to display the array
// void printArray(int arr[], int n) {
//     for (int i = 0; i < n; i++) {
//         printf("%d ", arr[i]);
//     }
//     printf("\n");
// }

// int main() {
//     int n;

//     // Prompt the user to enter the number of elements
//     printf("Enter the number of elements: ");
//     scanf("%d", &n);

//     // Declare an array of size 'n'
//     int arr[n];

//     // Input array elements from the user
//     printf("Enter %d elements: ", n);
//     for (int i = 0; i < n; i++) {
//         scanf("%d", &arr[i]);
//     }

//     // Perform Bubble Sort on the array
//     bubbleSort(arr, n);

//     // Display the sorted array
//     printf("Sorted array: ");
//     printArray(arr, n);

//     return 0;
// }

// // int *arr pass

// if the array is already sorted

#include <stdio.h>
#include <stdlib.h>

// Function to implement Bubble Sort with early exit if the array is already sorted
void bubbleSort(int arr[], int n) {
    // Outer loop to go through each element of the array
    for (int i = 0; i < n-1; i++) {
        // Variable to check if any swaps were made during this pass
        int swapped = 0;
        
        // Inner loop to perform comparisons and swapping in the unsorted portion of the array
        for (int j = 0; j < n-i-1; j++) {
            // If the current element is greater than the next element, swap them
            if (arr[j] > arr[j+1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                swapped = 1;  // Mark that a swap has occurred
            }
        }

        // If no elements were swapped in the inner loop, the array is already sorted
        if (swapped == 0) {
            break;  // Exit early, as the array is already sorted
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

    // Perform Bubble Sort on the array
    bubbleSort(arr, n);

    // Display the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    free(arr);

    return 0;
}


// Time Complexity:
// Best Case: 
// 𝑂
// (
// 𝑛
// )
// O(n) when the array is already sorted (thanks to the early exit check).
// Worst and Average Case: 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  ) because in the worst case, every pair of elements is compared and swapped, leading to 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  ) operations.