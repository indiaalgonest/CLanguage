

/* Exercise 7: print the first N terms of the Fibonacci series, using recursion
 * Compile: gcc -Wall -Wextra -o ex7 exercise7_fibonacci_series.c
 *
 * Solution A calls the recursive fibonacci(i) for every term (as in Lecture 3).
 * Solution B (bonus) is a recursive function that carries the last two terms along,
 * so it makes only one call per term.
 * N is limited to 40: solution A repeats a lot of work for large N.
 */
#include <stdio.h>

int fibonacci(int n) {
    if (n == 0)
        return 0;
    else if (n == 1)
        return 1;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

void printFibB(int count, int a, int b) {
    if (count == 0)                     /* Base case: no more terms to print */
        return;
    printf("%d ", a);
    printFibB(count - 1, b, a + b);     /* shift the pair forward */
}

int main(void) {
    int n;
    printf("How many terms (1 to 40)? ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 40) {
        printf("Invalid input!\n");
        return 1;
    }
    printf("Solution A: ");
    for (int i = 0; i < n; i++)
        printf("%d ", fibonacci(i));
    printf("\nSolution B: ");
    printFibB(n, 0, 1);
    printf("\n");
    return 0;
}
