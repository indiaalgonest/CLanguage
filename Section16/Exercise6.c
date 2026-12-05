/* Exercise 6: convert a decimal number to binary and print it, using recursion
 * Compile: gcc -Wall -Wextra -o ex6 exercise6_decimal_to_binary.c */
#include <stdio.h>

void toBinary(int n) {
    if (n == 0)                         /* Base case: nothing left to divide */
        return;
    toBinary(n / 2);                    /* first the higher bits ... */
    printf("%d", n % 2);                /* ... then this bit, on the way back up */
}

int main(void) {
    int n;
    printf("Enter a non-negative number: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input!\n");
        return 1;
    }
    printf("Binary of %d = ", n);
    if (n == 0)
        printf("0");                    /* special case: toBinary(0) prints nothing */
    else
        toBinary(n);
    printf("\n");
    return 0;
}
