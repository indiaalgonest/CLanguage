#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int initialized = 5;          /* data segment        */
int uninitialized;            /* bss (zero filled)   */

void function(void) {}        /* code / text segment */

int main(void) {
    int local = 1;                         /* stack */
    int *heap = malloc(sizeof(int));       /* heap  */

    printf("code  (function)      : %p\n", (void *)(uintptr_t)function);
    printf("data  (initialized)   : %p\n", (void *)&initialized);
    printf("bss   (uninitialized) : %p\n", (void *)&uninitialized);
    printf("heap  (malloc)        : %p\n", (void *)heap);
    printf("stack (local)         : %p\n", (void *)&local);

    uintptr_t c = (uintptr_t)function, d = (uintptr_t)&initialized, b = (uintptr_t)&uninitialized;
    uintptr_t h = (uintptr_t)heap, s = (uintptr_t)&local;
    printf("order code < data < bss < heap < stack: %s\n", (c < d && d < b && b < h && h < s) ? "yes" : "no");

    free(heap);
    return 0;
}
