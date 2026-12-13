#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITEMS 1'000

[[nodiscard]]
static bool is_valid_index(int index) {
    return index >= 0 && index < MAX_ITEMS;
}

int main(void) {
    int flags = 0b0000'0101;
    int *items = malloc(MAX_ITEMS * sizeof(int));
    if (items == nullptr) {
        return 1;
    }
    bool ok = is_valid_index(999);
    printf("flags=%d ok=%d\n", flags, ok);
    free(items);
    return 0;
}
