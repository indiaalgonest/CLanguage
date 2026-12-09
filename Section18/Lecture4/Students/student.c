#include <stdio.h>
#include <string.h>
#include "student.h"

void inputStudent(Student *s) {
    printf("Enter student name: ");
    scanf(" %[^\n]s", s->name);
    printf("Enter student roll: ");
    scanf("%d", &s->roll);
    printf("Enter student marks: ");
    scanf("%f", &s->marks);
}

void displayStudent(Student s) {
     printf("\n----- Student Details -----\n");
    printf("Name    : %s\n", s.name);
    printf("Roll    : %d\n", s.roll);
    printf("Marks   : %.2f\n", s.marks);
}
float calculateGradePoint(float marks) {
    return marks / 10.0;
}