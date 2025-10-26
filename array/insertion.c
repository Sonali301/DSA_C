#include <stdio.h>   // Standard input-output library
#include <stdlib.h>  // Library for dynamic memory allocation

// Function prototypes
void createArray(int **array, int *size);
void insertElement(int **array, int *size, int element, int position);
void deleteElement(int **array, int *size, int position);
void displayArray(int *array, int size);

int main() {
    int *array = NULL; // Pointer to the dynamically allocated array
    int size = 0;      // Variable to store the size of the array
    int choice, element, position;

    while (1) { // Infinite loop for menu-driven program
        // Display menu options
        printf("\nMenu:\n");
        printf("1. Create Array\n");
        printf("2. Insert Element\n");
        printf("3. Delete Element\n");
        printf("4. Display Array\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createArray(&array, &size);
                break;
            case 2:
                printf("Enter the element to insert: ");
                scanf("%d", &element);
                printf("Enter the position to insert (1 to %d): ", size + 1);
                scanf("%d", &position);
                insertElement(&array, &size, element, position);
                break;
            case 3:
                printf("Enter the position to delete (1 to %d): ", size);
                scanf("%d", &position);
                deleteElement(&array, &size, position);
                break;
            case 4:
                displayArray(array, size);
                break;
            case 5:
                free(array); // Free the allocated memory before exiting
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

// Function to create the array
void createArray(int **array, int *size) {
    printf("Enter the size of the array: ");
    scanf("%d", size);

    // Allocate memory for the array
    *array = (int *)malloc(*size * sizeof(int));

    if (*array == NULL) { // Check if memory allocation was successful
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("Enter %d elements: ", *size);
    for (int i = 0; i < *size; i++) {
        scanf("%d", &(*array)[i]);
    }
}

// Function to insert an element into the array
void insertElement(int **array, int *size, int element, int position) {
    if (position < 1 || position > *size + 1) { // Validate position
        printf("Invalid position!\n");
        return;
    }

    // Reallocate memory to accommodate the new element
    *array = (int *)realloc(*array, (*size + 1) * sizeof(int));

    if (*array == NULL) { // Check if reallocation was successful
        printf("Memory reallocation failed!\n");
        exit(1);
    }

    // Shift elements to the right to make space for the new element
    for (int i = *size; i >= position; i--) {
        (*array)[i] = (*array)[i - 1];
    }

    (*array)[position - 1] = element; // Insert the new element
    (*size)++; // Increase the size of the array
    printf("Element inserted successfully.\n");
}

// Function to delete an element from the array
void deleteElement(int **array, int *size, int position) {
    if (position < 1 || position > *size) { // Validate position
        printf("Invalid position!\n");
        return;
    }

    // Shift elements to the left to fill the gap
    for (int i = position - 1; i < *size - 1; i++) {
        (*array)[i] = (*array)[i + 1];
    }

    // Reallocate memory to shrink the array
    *array = (int *)realloc(*array, (*size - 1) * sizeof(int));

    if (*array == NULL && *size > 1) { // Check if reallocation was successful
        printf("Memory reallocation failed!\n");
        exit(1);
    }

    (*size)--; // Decrease the size of the array
    printf("Element deleted successfully.\n");
}

// Function to display the elements of the array
void displayArray(int *array, int size) {
    if (size == 0) {
        printf("Array is empty!\n");
        return;
    }

    printf("Array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}
