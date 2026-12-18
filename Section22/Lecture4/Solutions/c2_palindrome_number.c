#include <stdio.h>
#include <string.h>

/* Is the integer a palindrome? No string conversion. */
int isPalindrome(int n) {
    if (n < 0) return 0;                   /* negative numbers are never palindromes */

    long long original = n;
    long long reversed = 0;                /* long long: the reverse may not fit in int */
    while (n > 0) {
        reversed = reversed * 10 + n % 10; /* take the last digit, append it */
        n = n / 10;
    }
    return reversed == original;
}

int main(void) {
    int tests[] = {121, -121, 10, 0, 7, 12321, 123, 2147447412, 2147483647};
    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++)
        printf("%d -> %s\n", tests[i], isPalindrome(tests[i]) ? "true" : "false");

    /* extra check against the string method, for 0..200000 */
    int bad = 0;
    for (int x = 0; x <= 200000; x++) {
        char s[16];
        sprintf(s, "%d", x);
        int len = (int)strlen(s), ok = 1;
        for (int a = 0, b = len - 1; a < b; a++, b--) if (s[a] != s[b]) ok = 0;
        if (ok != isPalindrome(x)) bad++;
    }
    printf("compared with the string method for 0..200000: %d mismatches\n", bad);
    return 0;
}
