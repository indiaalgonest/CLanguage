#include <stdio.h>

int main(void) {
    int    nums[3]  = {10, 20, 30};
    char   chars[3] = {'a', 'b', 'c'};
    double reals[3] = {1.5, 2.5, 3.5};

    int    *ip = nums;
    char   *cp = chars;
    double *dp = reals;

    /* distance in bytes between p and p + 1 */
    printf("int    : p+1 is %ld bytes after p\n", (char *)(ip + 1) - (char *)ip);
    printf("char   : p+1 is %ld bytes after p\n", (char *)(cp + 1) - (char *)cp);
    printf("double : p+1 is %ld bytes after p\n", (char *)(dp + 1) - (char *)dp);

    printf("*(ip + 2) = %d\n", *(ip + 2));    /* same as nums[2] */
    return 0;
}
