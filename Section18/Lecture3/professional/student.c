// student.c
#include <stdio.h>
#include "student.h"

void printStudent(const Student *s) {
    printf("%d %s %.1f\n", s->roll, s->name, s->marks);
}

float average(const Student *list, int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) sum += list[i].marks;
    return n ? sum / n : 0;
}
