#include <stdio.h>
#include "student.h"

int main() {
    Student s;
    printf("Enter Student Details:\n");
    inputStudent(&s);
    displayStudent(s);
    float gradePoint = calculateGradePoint(s.marks);
    printf("Grade Point: %.2f\n", gradePoint);
    return 0;
}