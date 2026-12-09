#ifndef STUDENT_H
#define STUDENT_H

struct Student {
    int roll;
    char name[50];
    float marks;
};

// Function declarations
void inputStudent(struct Student *s);
void displayStudent(struct Student s);
float calculateGradePoint(float marks);

#endif
