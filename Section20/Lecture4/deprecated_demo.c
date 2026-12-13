#include <stdio.h>

[[deprecated("Use new_function() instead")]]
void old_function(void) {
    printf("old\n");
}

void new_function(void) {
    printf("new\n");
}

int main(void) {
    old_function();
    new_function();
    return 0;
}
