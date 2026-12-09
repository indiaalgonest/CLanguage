#include <stdio.h>
#include "student.h"

int main() {
    struct Student s1;

    printf("Enter Student Details:\n");
    inputStudent(&s1);

    displayStudent(s1);

    float gp = calculateGradePoint(s1.marks);
    printf("Grade Point: %.2f\n", gp);

    return 0;
}
