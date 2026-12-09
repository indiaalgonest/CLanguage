#ifndef STUDENT_H
#define STUDENT_H
typedef struct {
    char name[100];
    int roll;
    float marks;
} Student;
// Function declarations
void inputStudent(Student *s);
void displayStudent(Student s);
float calculateGradePoint(float marks);
#endif
