/* Exercise 4: print all elements of an array using recursion
 * Compile: gcc -Wall -Wextra -o ex4 exercise4_print_array.c */
#include <stdio.h>

#define MAX 100

void printArray(int arr[], int size, int index) {
    if (index == size)                  /* Base case: past the last element */
        return;
    printf("%d ", arr[index]);          /* print this element ... */
    printArray(arr, size, index + 1);   /* ... then the rest */
}

int main(void) {
    int arr[MAX], n;
    printf("How many elements (1 to %d)? ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid size!\n");
        return 1;
    }
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input!\n");
            return 1;
        }
    }
    printf("Array elements: ");
    printArray(arr, n, 0);
    printf("\n");
    return 0;
}

