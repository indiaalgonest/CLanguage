#include <stdio.h>
#include <myheader.h>     /* looks only in system folders (and -I folders) */

int main(void) {
    puts(GREETING);
    return 0;
}
