#ifndef STUDENT_H
#define STUDENT_H

#define MAX 100
#define NAME_SIZE 50

struct Student {
    int roll;
    char name[NAME_SIZE];
    float marks;
};

/* Shared data: defined in student.c */
extern struct Student students[MAX];
extern int count;

/* Student operations */
void addStudent(void);
void displayAllStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

#endif
