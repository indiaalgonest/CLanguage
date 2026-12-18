#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *a = malloc(5 * sizeof *a);      /* one argument: total bytes   */
    int *b = calloc(5, sizeof *b);       /* two arguments: count, size  */
    if (!a || !b) return 1;
    for (int i = 0; i < 5; i++) a[i] = (i + 1) * 10;  /* we must set malloc memory ourselves */
    printf("malloc after we set it: ");
    for (int i = 0; i < 5; i++) printf("%d ", a[i]);
    printf("\ncalloc, untouched     : ");
    for (int i = 0; i < 5; i++) printf("%d ", b[i]);
    printf("\n");
    free(a); free(b);
    return 0;
}
