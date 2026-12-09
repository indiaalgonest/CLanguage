// student.h
#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME 30

typedef struct {
    char name[MAX_NAME];
    int roll;
    float marks;
} Student;

void printStudent(const Student *s);
float average(const Student *list, int n);

#endif /* STUDENT_H */
