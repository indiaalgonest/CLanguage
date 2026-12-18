#include <stdio.h>

/* Return the index of the first non-repeating character, or -1. */
int firstUniqChar(const char *s) {
    int count[256] = {0};                  /* how many times each character appears */

    for (int i = 0; s[i] != '\0'; i++)     /* pass 1: count */
        count[(unsigned char)s[i]]++;

    for (int i = 0; s[i] != '\0'; i++)     /* pass 2: first character with count 1 */
        if (count[(unsigned char)s[i]] == 1) return i;

    return -1;
}

int main(void) {
    const char *tests[] = {"leetcode", "loveleetcode", "aabb", "", "z", "abcabcd"};
    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++) {
        int idx = firstUniqChar(tests[i]);
        if (idx >= 0) printf("\"%s\" -> %d  (character '%c')\n", tests[i], idx, tests[i][idx]);
        else          printf("\"%s\" -> -1\n", tests[i]);
    }
    return 0;
}
