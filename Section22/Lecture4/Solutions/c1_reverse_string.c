#include <stdio.h>

/* Reverse a string in place, without library functions. */
void reverse(char *s) {
    int len = 0;
    while (s[len] != '\0') len++;          /* find the length ourselves */

    int start = 0;
    int end = len - 1;
    while (start < end) {                  /* swap until the pointers cross */
        char temp = s[start];
        s[start] = s[end];
        s[end] = temp;
        start++;
        end--;
    }
}

int main(void) {
    char tests[][20] = {"hello", "a", "", "ab", "racecar", "Hello World"};
    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++) {
        char copy[20];
        int j = 0;
        while ((copy[j] = tests[i][j]) != '\0') j++;
        reverse(tests[i]);
        printf("\"%s\" -> \"%s\"\n", copy, tests[i]);
    }
    return 0;
}
