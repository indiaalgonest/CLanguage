/* Exercise 3: GCD (HCF) using the Euclidean algorithm and recursion
 * Compile: gcc -Wall -Wextra -o ex3 exercise3_gcd.c */
#include <stdio.h>

int gcd(int a, int b) {
    if (b == 0)                         /* Base case: gcd(a, 0) = a */
        return a;
    return gcd(b, a % b);               /* Recursive case: gcd(b, a mod b) */
}

int main(void) {
    int a, b;
    printf("Enter two numbers: ");
    if (scanf("%d %d", &a, &b) != 2) {
        printf("Invalid input!\n");
        return 1;
    }
    if (a < 0) a = -a;                  /* ignore signs */
    if (b < 0) b = -b;
    printf("GCD of %d and %d = %d\n", a, b, gcd(a, b));
    return 0;
}
