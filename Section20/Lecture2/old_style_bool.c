#include <stdio.h>

#define TRUE 1
#define FALSE 0

int main(void) {
    int flag = TRUE;
    flag = 5;                    /* nothing stops this */
    printf("flag = %d\n", flag);
    return 0;
}
