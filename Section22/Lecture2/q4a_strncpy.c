#include <stdio.h>
#include <string.h>

int main(void) {
    char dst[5];

    strncpy(dst, "HelloWorld", 5);   /* copies 5 letters, no '\0' added */
    dst[4] = '\0';                   /* FIX: add the terminator ourselves */

    printf("dst = %s\n", dst);       /* prints Hell */
    return 0;
}
