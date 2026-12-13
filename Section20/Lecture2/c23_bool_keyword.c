/* C23: no #include <stdbool.h> needed */
#include <stdio.h>

int main(void) {
    bool is_active = true;
    bool has_error = false;
    printf("%d %d\n", is_active, has_error);
    return 0;
}
