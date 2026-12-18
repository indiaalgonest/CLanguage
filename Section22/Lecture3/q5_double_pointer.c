#include <stdio.h>
#include <stdlib.h>

void wrong(int *p) {          /* gets a COPY of the pointer */
    p = malloc(sizeof(int));  /* changes only the copy, not the caller's pointer */
    *p = 1;
    free(p);
}

void right(int **pp) {        /* gets the ADDRESS of the pointer */
    *pp = malloc(sizeof(int));
    **pp = 99;
}

int main(void) {
    int x = 10;
    int *p = &x;
    int **pp = &p;
    printf("x = %d, *p = %d, **pp = %d\n", x, *p, **pp);

    int *q = NULL;
    wrong(q);
    printf("after wrong(): q is %s\n", q == NULL ? "still NULL" : "set");
    right(&q);
    printf("after right(): q is %s, *q = %d\n", q == NULL ? "still NULL" : "set", *q);
    free(q);
    return 0;
}
