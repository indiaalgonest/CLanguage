#include <stdio.h>

/* Merge two sorted arrays into out[]. Returns the merged length. */
int mergeSorted(const int *a, int n, const int *b, int m, int *out) {
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {               /* take the smaller front item */
        if (a[i] <= b[j]) out[k++] = a[i++];
        else              out[k++] = b[j++];
    }
    while (i < n) out[k++] = a[i++];       /* copy what is left of a */
    while (j < m) out[k++] = b[j++];       /* copy what is left of b */
    return k;
}

void show(const char *label, const int *a, int n) {
    printf("%s[", label);
    for (int i = 0; i < n; i++) printf("%d%s", a[i], i < n - 1 ? ", " : "");
    printf("]\n");
}

int main(void) {
    int out[20], len;

    int a1[] = {1, 3, 5}, b1[] = {2, 4, 6};
    len = mergeSorted(a1, 3, b1, 3, out);  show("example         : ", out, len);

    int a2[] = {1, 2, 3}, b2[] = {10, 20};
    len = mergeSorted(a2, 3, b2, 2, out);  show("different size  : ", out, len);

    int a3[] = {1, 3, 3}, b3[] = {3, 4};
    len = mergeSorted(a3, 3, b3, 2, out);  show("duplicates      : ", out, len);

    int b4[] = {-5, 0, 7};
    len = mergeSorted(a1, 0, b4, 3, out);  show("first is empty  : ", out, len);

    len = mergeSorted(a1, 3, b4, 0, out);  show("second is empty : ", out, len);
    return 0;
}
