#include <stdio.h>
#include <string.h>

int main(void) {
    char dst[5];                     /* room for only 5 characters */

    strcpy(dst, "HelloWorld");       /* BUG: needs 11 bytes, no size check */

    printf("dst = %s\n", dst);
    return 0;
}
