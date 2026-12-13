#include <stdio.h>
#include <stdbool.h>

int main(void) {
    // single-line comment
    long long big = 9000000000LL;
    bool ok = true;
    int n = 3;
    int vla[n];
    for (int i = 0; i < n; i++) vla[i] = i;
    struct P { int x, y; } p = { .y = 2, .x = 1 };
    printf("%lld %d %d %d\n", big, ok, vla[2], p.y);
    return 0;
}
