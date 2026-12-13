#include <stdio.h>

int main(void) {
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__ = %ldL\n", (long)__STDC_VERSION__);
#else
    printf("__STDC_VERSION__ is not defined (C89/C90)\n");
#endif
    return 0;
}
