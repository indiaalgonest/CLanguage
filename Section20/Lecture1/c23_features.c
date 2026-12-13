#include <stdio.h>

int main(void) {
    int *p = nullptr;          /* C23 */
    bool ok = true;            /* C23: keyword */
    int big = 1'000'000;       /* C23: digit separator */
    int mask = 0b1010;         /* C23: binary literal */
    printf("%d %d %d %d\n", p == nullptr, ok, big, mask);
    return 0;
}
