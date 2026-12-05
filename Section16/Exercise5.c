/* Exercise 5: check whether a number is prime, using recursion
 * Compile: gcc -Wall -Wextra -o ex5 exercise5_prime.c */
#include <stdio.h>

/* Returns 1 if n has no divisor from i upwards (up to the square root). */
int isPrime(int n, int i) {
    if (n <= 1)                         /* 0, 1 and negatives are not prime */
        return 0;
    if (i > n / i)                      /* Base case: i * i > n, no divisor found */
        return 1;
    if (n % i == 0)                     /* Base case: found a divisor */
        return 0;
    return isPrime(n, i + 1);           /* Recursive case: try the next divisor */
}

int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input!\n");
        return 1;
    }
    if (isPrime(n, 2))
        printf("%d is a prime number\n", n);
    else
        printf("%d is not a prime number\n", n);
    return 0;
}