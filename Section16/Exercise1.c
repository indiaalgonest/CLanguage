/* Exercise 1: sum of digits using recursion
 * Compile: gcc -Wall -Wextra -o ex1 exercise1_sum_of_digits.c */
#include <stdio.h>

long sumDigits(long n) {
    if (n == 0)                         /* Base case: no digits left */
        return 0;
    return (n % 10) + sumDigits(n / 10);   /* last digit + sum of the rest */
}

int main(void) {
    long n;
    printf("Enter a number: ");
    if (scanf("%ld", &n) != 1) {
        printf("Invalid input!\n");
        return 1;
    }
    if (n < 0)
        n = -n;                         /* ignore the sign */
    printf("Sum of digits = %ld\n", sumDigits(n));
    return 0;
}