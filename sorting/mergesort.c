// #include <stdio.h>
// #include <stdlib.h>

// // Function to merge two subarrays
// void merge(int arr[], int low, int mid, int high) {
//     int i = low;      // Pointer for the left subarray
//     int j = mid + 1;  // Pointer for the right subarray
//     int k = low;      // Pointer for the temporary array
//     int temp[(high - low )+ 1]; // Temporary array to store merged result

//     // Merge elements from the two subarrays into the temporary array
//     while (i <= mid && j <= high) {
//         if (arr[i] < arr[j]) {  // If the element in the left subarray is smaller
//             temp[k] = arr[i];
//             i++;  // Move to the next element in the left subarray
//         } else {                 // If the element in the right subarray is smaller or equal
//             temp[k] = arr[j];
//             j++;  // Move to the next element in the right subarray
//         }
//         k++;  // Move to the next position in the temporary array
//     }

//     // Copy any remaining elements from the left subarray
//     while (i <= mid) {
//         temp[k] = arr[i];
//         i++;
//         k++;
//     }

//     // Copy any remaining elements from the right subarray
//     while (j <= high) {
//         temp[k] = arr[j];
//         j++;
//         k++;
//     }

//     // Copy the sorted elements from the temporary array back to the original array
//     for (i = low; i <= high; i++) {
//         arr[i] = temp[i];
//     }
// }

// // Function to perform Merge Sort
// void mergeSort(int arr[], int low, int high) {
//     if (low < high) { // Base condition: If the array has more than one element
//         int mid = low + (high - low) / 2; // Calculate the middle index

//         // Recursively sort the left half
//         mergeSort(arr, low, mid);

//         // Recursively sort the right half
//         mergeSort(arr, mid + 1, high);

//         // Merge the two sorted halves
//         merge(arr, low, mid, high);
//     }
// }

// // Function to print the array
// void printArray(int arr[], int n) {
//     for (int i = 0; i < n; i++) {
//         printf("%d ", arr[i]);
//     }
//     printf("\n");
// }

// int main() {
//     int n;

//     // Input the number of elements
//     printf("Enter the number of elements: ");
//     scanf("%d", &n);

//     // Dynamically allocate memory for the array
//     int *arr = (int *)malloc(n * sizeof(int));

//     // Input the array elements
//     printf("Enter %d elements: ", n);
//     for (int i = 0; i < n; i++) {
//         scanf("%d", &arr[i]);
//     }

//     // Perform Merge Sort
//     mergeSort(arr, 0, n - 1);

//     // Print the sorted array
//     printf("Sorted array: ");
//     printArray(arr, n);

//     // Free allocated memory
//     free(arr);

//     return 0;
// }


// Time Complexity Analysis
// Best Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)

// Even if the array is already sorted, the algorithm still divides and merges the array.
// Worst Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)

// Always divides the array and performs 
// 𝑂
// (
// 𝑛
// )
// O(n) merge operations at each level.
// Average Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)

// Independent of input order, the divide-and-merge process is the same.
// Breakdown of Time Complexity:
// Divide Step: Dividing the array into two halves takes 
// 𝑂
// (
// 1
// )
// O(1) at each level and is repeated 
// log
// ⁡
// 𝑛
// logn times.
// Merge Step: Merging two subarrays takes 
// 𝑂
// (
// 𝑛
// )
// O(n) at each level.
// Across all levels:
// Total Work
// =
// 𝑛
// +
// 𝑛
// +
// 𝑛
// +
// …
// (
// log
// ⁡
// 𝑛
//  times
// )
// =
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// Total Work=n+n+n+…(logn times)=O(nlogn)
// Space Complexity
// Auxiliary Space: 
// 𝑂
// (
// 𝑛
// )
// O(n)
// Temporary array temp is used during merging.
// Recursion Stack Space: 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn)
// Due to recursive function calls, the recursion depth is 
// log
// ⁡
// 𝑛
// logn.

#include <stdio.h>
#include <stdlib.h>

// Function to merge two subarrays
void merge(int arr[], int low, int mid, int high) {
    int i = low;      // Pointer for the left subarray
    int j = mid + 1;  // Pointer for the right subarray
    int k = low;      // Pointer for the temporary array

    // Dynamically allocate memory for the temporary array
    int *temp = (int*)malloc((high - low + 1) * sizeof(int));

    // Merge elements from the two subarrays into the temporary array
    while (i <= mid && j <= high) {
        if (arr[i] < arr[j]) {  // If the element in the left subarray is smaller
            temp[k - low] = arr[i];
            i++;  // Move to the next element in the left subarray
        } else {                 // If the element in the right subarray is smaller or equal
            temp[k - low] = arr[j];
            j++;  // Move to the next element in the right subarray
        }
        k++;  // Move to the next position in the temporary array
    }

    // Copy any remaining elements from the left subarray
    while (i <= mid) {
        temp[k - low] = arr[i];
        i++;
        k++;
    }

    // Copy any remaining elements from the right subarray
    while (j <= high) {
        temp[k - low] = arr[j];
        j++;
        k++;
    }

    // Copy the sorted elements from the temporary array back to the original array
    for (i = low; i <= high; i++) {
        arr[i] = temp[i - low];
    }

    // Free the dynamically allocated memory
    free(temp);
}

// Function to perform Merge Sort
void mergeSort(int arr[], int low, int high) {
    if (low < high) { // Base condition: If the array has more than one element
        int mid = low + (high - low) / 2; // Calculate the middle index

        // Recursively sort the left half
        mergeSort(arr, low, mid);

        // Recursively sort the right half
        mergeSort(arr, mid + 1, high);

        // Merge the two sorted halves
        merge(arr, low, mid, high);
    }
}

// Function to print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int n;

    // Input the number of elements
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    // Dynamically allocate memory for the array
    int *arr = (int *)malloc(n * sizeof(int));

    // Input the array elements
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Perform Merge Sort
    mergeSort(arr, 0, n - 1);

    // Print the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    // Free allocated memory
    free(arr);

    return 0;
}
