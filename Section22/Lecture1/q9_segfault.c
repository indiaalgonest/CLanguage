#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    int which = argc > 1 ? atoi(argv[1]) : 0;
    if (which == 1) { int *p = NULL; *p = 5; }                         /* NULL dereference */
    if (which == 2) { int *p = malloc(sizeof *p); free(p); *p = 5; }   /* use after free   */
    puts("finished");
    return 0;
}
