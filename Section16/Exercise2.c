/* Exercise 2: count the digits of an integer using recursion
 * Compile: gcc -Wall -Wextra -o ex2 exercise2_count_digits.c */
#include <stdio.h>

int countDigits(long n) {
    if (n < 10)                         /* Base case: one digit left (0 counts as 1 digit) */
        return 1;
    return 1 + countDigits(n / 10);     /* this digit + the digits of the rest */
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
    printf("Number of digits = %d\n", countDigits(n));
    return 0;
}
