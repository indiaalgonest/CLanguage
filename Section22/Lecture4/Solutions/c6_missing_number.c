#include <stdio.h>

/* Sum method: expected sum 0..n minus the actual sum. O(n) time, O(1) space. */
int missingNumber(const int *a, int n) {
    long long expected = (long long)n * (n + 1) / 2;
    long long actual = 0;
    for (int i = 0; i < n; i++) actual += a[i];
    return (int)(expected - actual);
}

/* XOR method: equal numbers cancel out. */
int missingNumberXor(const int *a, int n) {
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ a[i];
    return x;
}

/* Brute force: check each value 0..n by scanning. O(n^2). */
int missingNumberBrute(const int *a, int n) {
    for (int v = 0; v <= n; v++) {
        int found = 0;
        for (int i = 0; i < n; i++) if (a[i] == v) found = 1;
        if (!found) return v;
    }
    return -1;
}

int main(void) {
    int t1[] = {3, 0, 1};
    int t2[] = {0, 1};
    int t3[] = {9, 6, 4, 2, 3, 5, 7, 0, 1};
    int t4[] = {0};
    int t5[] = {1};
    printf("[3 0 1]                 -> %d\n", missingNumber(t1, 3));
    printf("[0 1]                   -> %d\n", missingNumber(t2, 2));
    printf("[9 6 4 2 3 5 7 0 1]     -> %d\n", missingNumber(t3, 9));
    printf("[0]                     -> %d\n", missingNumber(t4, 1));
    printf("[1]                     -> %d\n", missingNumber(t5, 1));
    int bad = 0;
    int *all[] = {t1, t2, t3, t4, t5};
    int len[] = {3, 2, 9, 1, 1};
    for (int i = 0; i < 5; i++)
        if (missingNumber(all[i], len[i]) != missingNumberXor(all[i], len[i]) ||
            missingNumber(all[i], len[i]) != missingNumberBrute(all[i], len[i])) bad++;
    printf("sum, XOR and brute force agree on all 5 tests: %s\n", bad == 0 ? "yes" : "NO");
    return 0;
}
