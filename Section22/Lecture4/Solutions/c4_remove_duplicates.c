#include <stdio.h>

/* Remove duplicates from a sorted array in place. Returns the new length. */
int removeDuplicates(int *a, int n) {
    if (n == 0) return 0;
    int write = 1;                         /* next position for a new unique value */
    for (int read = 1; read < n; read++) {
        if (a[read] != a[read - 1]) {      /* a new value appeared */
            a[write] = a[read];
            write++;
        }
    }
    return write;
}

void show(int *a, int n, int newLen) {
    printf("length = %d, array = [", newLen);
    for (int i = 0; i < newLen; i++) printf("%d%s", a[i], i < newLen - 1 ? ", " : "");
    printf("]\n");
    (void)n;
}

int main(void) {
    int t1[] = {1, 1, 2, 2, 3, 4, 4};
    int t2[] = {1, 2, 3, 4};
    int t3[] = {7, 7, 7};
    int t4[] = {5};
    show(t1, 7, removeDuplicates(t1, 7));
    show(t2, 4, removeDuplicates(t2, 4));
    show(t3, 3, removeDuplicates(t3, 3));
    show(t4, 1, removeDuplicates(t4, 1));
    printf("empty array -> length %d\n", removeDuplicates(t4, 0));
    return 0;
}
