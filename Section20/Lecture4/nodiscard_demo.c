#include <stdio.h>

[[nodiscard]]
int compute_important_value(void) {
    return 42;
}

int main(void) {
    compute_important_value();                 /* ignored */
    int v = compute_important_value();         /* used */
    printf("%d\n", v);
    return 0;
}
