/* Section 16, Lecture 3: Classic Examples (Factorial, Fibonacci, etc.)
 *
 * Compile:  gcc -Wall -Wextra -o classic_demo lecture3_classic_examples_demo.c
 * Run:      ./classic_demo
 *
 * Note: int is 32 bits on most systems, so factorial(13) and larger overflow.
 */
#include <stdio.h>

/* Example 1: factorial */
int factorial(int n) {
    if (n == 0 || n == 1)               /* Base case */
        return 1;
    else
        return n * factorial(n - 1);    /* Recursive case */
}

/* Same function, printing the call stack growing and shrinking (dry run). */
int factorialTrace(int n, int depth) {
    printf("%*scall factorial(%d)\n", depth * 2, "", n);
    int result;
    if (n == 0 || n == 1)
        result = 1;
    else
        result = n * factorialTrace(n - 1, depth + 1);
    printf("%*sfactorial(%d) returns %d\n", depth * 2, "", n, result);
    return result;
}

/* Example 2: Fibonacci, with a counter to show how many calls it makes. */
static long fibCalls = 0;
int fibonacci(int n) {
    fibCalls++;
    if (n == 0)
        return 0;
    else if (n == 1)
        return 1;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

/* Example 3: sum of the first n natural numbers */
int sum(int n) {
    if (n == 0)
        return 0;
    else
        return n + sum(n - 1);
}

/* Example 4: x to the power n */
int power(int x, int n) {
    if (n == 0)
        return 1;
    else
        return x * power(x, n - 1);
}

/* Example 5: print n down to 1 */
void printReverse(int n) {
    if (n == 0)
        return;
    printf("%d ", n);
    printReverse(n - 1);
}

int main(void) {
    printf("Example 1: factorial\n");
    for (int i = 0; i <= 5; i++)
        printf("%d! = %d\n", i, factorial(i));
    printf("\nDry run of factorial(5):\n");
    factorialTrace(5, 0);

    printf("\nExample 2: Fibonacci series (first 10 terms)\n");
    for (int i = 0; i < 10; i++)
        printf("%d ", fibonacci(i));
    printf("\n");
    int counts[] = { 5, 10, 20, 30 };
    for (int i = 0; i < 4; i++) {
        fibCalls = 0;
        int value = fibonacci(counts[i]);
        printf("fibonacci(%d) = %d, made %ld calls\n", counts[i], value, fibCalls);
    }

    printf("\nExample 3: sum of first N numbers\n");
    printf("sum(5) = %d\n", sum(5));
    printf("sum(100) = %d\n", sum(100));

    printf("\nExample 4: power\n");
    printf("power(2, 10) = %d\n", power(2, 10));
    printf("power(3, 4) = %d\n", power(3, 4));
    printf("power(5, 0) = %d\n", power(5, 0));

    printf("\nExample 5: print N to 1\n");
    printReverse(5);
    printf("\n");
    return 0;
}