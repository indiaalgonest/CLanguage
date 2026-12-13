#include <stdio.h>
#include <stddef.h>

#define KIND(x) _Generic((x), \
    int: "int", \
    void *: "void pointer", \
    nullptr_t: "nullptr_t", \
    default: "other")

int main(void) {
    printf("NULL    -> %s\n", KIND(NULL));
    printf("nullptr -> %s\n", KIND(nullptr));
    printf("0       -> %s\n", KIND(0));
    int n = 0;
    (void)n;
    return 0;
}
