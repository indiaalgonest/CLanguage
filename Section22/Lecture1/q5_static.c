#include <stdio.h>
void counter(void) {
    static int s = 0;   /* initialised once */
    int a = 0;          /* new every call   */
    s++; a++;
    printf("static = %d, automatic = %d\n", s, a);
}
int main(void) { counter(); counter(); counter(); return 0; }
