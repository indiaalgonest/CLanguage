#include <stdio.h>
#include <stdlib.h>

/* Kadane's algorithm: O(n) time, O(1) space. */
int maxSubarray(const int *a, int n) {
    int current = a[0];                    /* best sum ending at this position */
    int best = a[0];                       /* best sum seen so far */
    for (int i = 1; i < n; i++) {
        if (current < 0) current = a[i];   /* a negative start only hurts: restart */
        else current = current + a[i];
        if (current > best) best = current;
    }
    return best;
}

/* Brute force: try every subarray. O(n^2). Used only to check the answer. */
int maxSubarrayBrute(const int *a, int n) {
    int best = a[0];
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += a[j];
            if (sum > best) best = sum;
        }
    }
    return best;
}

int main(void) {
    int t1[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int t2[] = {1};
    int t3[] = {5, 4, -1, 7, 8};
    int t4[] = {-3, -1, -2};
    printf("[-2 1 -3 4 -1 2 1 -5 4] -> %d\n", maxSubarray(t1, 9));
    printf("[1]                     -> %d\n", maxSubarray(t2, 1));
    printf("[5 4 -1 7 8]            -> %d\n", maxSubarray(t3, 5));
    printf("[-3 -1 -2] (all negative) -> %d\n", maxSubarray(t4, 3));

    srand(1);
    int bad = 0;
    for (int trial = 0; trial < 2000; trial++) {
        int n = 1 + rand() % 12, a[12];
        for (int i = 0; i < n; i++) a[i] = rand() % 21 - 10;
        if (maxSubarray(a, n) != maxSubarrayBrute(a, n)) bad++;
    }
    printf("compared with brute force on 2000 random arrays: %d mismatches\n", bad);
    return 0;
}
