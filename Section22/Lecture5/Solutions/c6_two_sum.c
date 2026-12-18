#include <stdio.h>
#include <stdlib.h>

/* Brute force: try every pair. O(n^2) time, O(1) space. */
int twoSumBrute(const int *nums, int n, int target, int *i1, int *i2) {
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (nums[i] + nums[j] == target) { *i1 = i; *i2 = j; return 1; }
    return 0;
}

/* Hash table: remember each number and its index. O(n) time, O(n) space. */
struct Entry { int used; int key; int index; };

static unsigned slot(int key, unsigned size) {
    return ((unsigned)key * 2654435761u) % size;
}

int twoSum(const int *nums, int n, int target, int *i1, int *i2) {
    unsigned size = 1;
    while (size < (unsigned)(2 * n)) size *= 2;          /* table at least twice as big */
    struct Entry *table = calloc(size, sizeof *table);
    if (table == NULL) return 0;

    for (int i = 0; i < n; i++) {
        long long need = (long long)target - nums[i];   /* the number we are looking for */
        if (need >= -2147483647LL - 1 && need <= 2147483647LL) {
            unsigned s = slot((int)need, size);
            while (table[s].used) {                      /* linear probing */
                if (table[s].key == (int)need) {         /* found the partner */
                    *i1 = table[s].index; *i2 = i;
                    free(table);
                    return 1;
                }
                s = (s + 1) % size;
            }
        }
        unsigned s = slot(nums[i], size);                /* store the current number */
        while (table[s].used) s = (s + 1) % size;
        table[s].used = 1; table[s].key = nums[i]; table[s].index = i;
    }
    free(table);
    return 0;
}

int main(void) {
    int a1[] = {2, 7, 11, 15}, a2[] = {3, 2, 4}, a3[] = {3, 3}, a4[] = {-1, -2, -3, -4, -5};
    int i1, i2;
    if (twoSum(a1, 4, 9, &i1, &i2))  printf("[2 7 11 15], target 9    -> [%d, %d]\n", i1, i2);
    if (twoSum(a2, 3, 6, &i1, &i2))  printf("[3 2 4], target 6        -> [%d, %d]\n", i1, i2);
    if (twoSum(a3, 2, 6, &i1, &i2))  printf("[3 3], target 6          -> [%d, %d]\n", i1, i2);
    if (twoSum(a4, 5, -8, &i1, &i2)) printf("[-1 -2 -3 -4 -5], -8     -> [%d, %d]\n", i1, i2);

    srand(7);
    int bad = 0;
    for (int trial = 0; trial < 3000; trial++) {
        int n = 2 + rand() % 14, a[16];
        for (int i = 0; i < n; i++) a[i] = rand() % 41 - 20;
        int target = rand() % 61 - 30;
        int b1 = 0, b2 = 0, h1 = 0, h2 = 0;
        int fb = twoSumBrute(a, n, target, &b1, &b2);
        int fh = twoSum(a, n, target, &h1, &h2);
        if (fb != fh) bad++;
        else if (fh && (h1 == h2 || a[h1] + a[h2] != target)) bad++;   /* the pair must be valid */
    }
    printf("hash table vs brute force on 3000 random cases: %d mismatches\n", bad);
    return 0;
}
