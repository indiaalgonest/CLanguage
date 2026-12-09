// main.c
#include <stdio.h>
#include "student.h"
#include "student.h"

int main(void) {
    Student list[2] = {{"Asha", 1, 80.5f}, {"Ravi", 2, 70.0f}};
    printStudent(&list[0]);
    printStudent(&list[1]);
    printf("Average = %.2f\n", average(list, 2));
    return 0;
}
