#include <stdio.h>
#include <string.h>
#include "student.h"

void inputStudent(struct Student *s) {
    printf("Enter Roll Number: ");
    scanf("%d", &s->roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s->name);

    printf("Enter Marks: ");
    scanf("%f", &s->marks);
}

void displayStudent(struct Student s) {
    printf("\n----- Student Details -----\n");
    printf("Roll  : %d\n", s.roll);
    printf("Name  : %s\n", s.name);
    printf("Marks : %.2f\n", s.marks);
}

float calculateGradePoint(float marks) {
    return marks / 10.0;
}
