#include <stdio.h>
#include <stdlib.h>

// Function to partition the array using the pivot as the first element
int partition(int arr[], int low, int high) {
    int pivot = arr[low];  // Choose the first element as the pivot
    int start = low;       // Pointer to the beginning of the subarray
    int end = high;        // Pointer to the end of the subarray

    while (start < end) {  // Continue until the pointers meet
        // Move `end` pointer to the left while elements are greater than the pivot
        while (arr[end] > pivot && start < end) {
            end--;
        }
        // Move `start` pointer to the right while elements are less than or equal to the pivot
        while (arr[start] <= pivot && start < end) {
            start++;
        }

        // If `start` and `end` have not crossed, swap the elements
        if (start < end) {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
        }
    }

    // Swap the pivot element with `arr[end]` to place it in its correct position
    arr[low] = arr[end];
    arr[end] = pivot;

    return end;  // Return the partition index
}

// Function to implement Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {  // Check if the array has more than one element
        int pi = partition(arr, low, high);  // Partition the array and get the pivot index

        // Recursively sort the elements before and after the partition
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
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

    // Perform Quick Sort on the array
    quickSort(arr, 0, n - 1);

    // Display the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    free(arr);

    return 0;
}


// Best Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)

// Happens when the pivot divides the array into two nearly equal parts at every level of recursion.
// Worst Case: 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  )

// Happens when the pivot is always the smallest or largest element, leading to unbalanced partitions (e.g., sorted or reverse-sorted arrays).
// Average Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)

// On average, the pivot divides the array into reasonably balanced parts.
// Space Complexity:
// In-place Sorting: No additional array is needed. However, the recursion stack requires space:
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn) in the best case.
// 𝑂
// (
// 𝑛
// )
// O(n) in the worst case.








// 1. Best Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)
// Scenario:

// The pivot divides the array into two nearly equal halves at every recursive step.
// This ensures that the depth of the recursion tree is minimized.
// Analysis:

// At each level of recursion, the array is partitioned, requiring 
// 𝑂
// (
// 𝑛
// )
// O(n) operations (comparing each element with the pivot).
// The recursion tree has approximately 
// log
// ⁡
// 𝑛
// logn levels because the array size is halved at each step.
// Total Work
// =
// 𝑛
// +
// 𝑛
// 2
// +
// 𝑛
// 4
// +
// …
// =
// 𝑛
// ×
// log
// ⁡
// 𝑛
// Total Work=n+ 
// 2
// n
// ​
//  + 
// 4
// n
// ​
//  +…=n×logn
// Example: When the pivot is chosen wisely (e.g., median or middle element), the partitions are balanced.

// 2. Worst Case: 
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  )
// Scenario:

// The pivot always ends up being the smallest or largest element, resulting in unbalanced partitions.
// This happens if the array is already sorted (or reverse sorted) and the pivot is the first or last element.
// Analysis:

// The recursion tree degenerates into a linked list, with each level of recursion processing all 
// 𝑛
// n elements except the pivot.
// The tree has 
// 𝑛
// n levels because only one element is removed at each step.
// Total Work
// =
// 𝑛
// +
// (
// 𝑛
// −
// 1
// )
// +
// (
// 𝑛
// −
// 2
// )
// +
// …
// +
// 1
// =
// 𝑛
// (
// 𝑛
// +
// 1
// )
// 2
// ≈
// 𝑂
// (
// 𝑛
// 2
// )
// Total Work=n+(n−1)+(n−2)+…+1= 
// 2
// n(n+1)
// ​
//  ≈O(n 
// 2
//  )
// Example: When the pivot is always the smallest or largest element (e.g., selecting arr[low] or arr[high] as the pivot in an already sorted array).

// 3. Average Case: 
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)
// Scenario:

// On average, the pivot divides the array into reasonably balanced partitions (not perfectly equal but not highly skewed either).
// Analysis:

// Each level of recursion processes 
// 𝑂
// (
// 𝑛
// )
// O(n) elements.
// The recursion depth is approximately 
// log
// ⁡
// 𝑛
// logn, as the array size is reduced geometrically.
// Total Work
// =
// 𝑛
// +
// 𝑛
// 2
// +
// 𝑛
// 4
// +
// …
// ≈
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// Total Work=n+ 
// 2
// n
// ​
//  + 
// 4
// n
// ​
//  +…≈O(nlogn)
// Statistical Justification:

// Assuming all possible pivots are equally likely, the partitions tend to balance out in the long run.
// Detailed Breakdown
// Case	Partitioning Behavior	Number of Levels	Work per Level	Total Time Complexity
// Best Case	Balanced (equal halves)	
// log
// ⁡
// 𝑛
// logn	
// 𝑂
// (
// 𝑛
// )
// O(n)	
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)
// Worst Case	Highly unbalanced	
// 𝑛
// n	
// 𝑂
// (
// 𝑛
// )
// O(n)	
// 𝑂
// (
// 𝑛
// 2
// )
// O(n 
// 2
//  )
// Average Case	Moderately balanced	
// log
// ⁡
// 𝑛
// logn	
// 𝑂
// (
// 𝑛
// )
// O(n)	
// 𝑂
// (
// 𝑛
// log
// ⁡
// 𝑛
// )
// O(nlogn)
// Space Complexity of Quick Sort
// In-place Algorithm:
// Quick Sort uses the original array and requires no extra space for storage.
// The additional space comes from the recursion stack:
// Best and Average Case: 
// 𝑂
// (
// log
// ⁡
// 𝑛
// )
// O(logn) stack frames.
// Worst Case: 
// 𝑂
// (
// 𝑛
// )
// O(n) stack frames (due to unbalanced partitions).
// Optimization for Time Complexity
// Choosing a Better Pivot:

// Select the median or a random pivot instead of always using the first or last element to avoid worst-case behavior.
// Hybrid Approaches:

// Switch to simpler sorting algorithms like Insertion Sort for small subarrays (e.g., arrays with size ≤ 10) to reduce overhead.
// Three-Way Partitioning:

// Handle arrays with many duplicate elements more efficiently by partitioning into three parts: less than pivot, equal to pivot, and greater than pivot.
