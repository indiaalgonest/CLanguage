/* Exercise 7: Combined - typedef struct + enum Grade, 2 students
   Grading: 90+ = A, 75-89 = B, 60-74 = C, 40-59 = D, below 40 = F
   Compile: gcc -Wall -Wextra exercise7_combined.c -o ex7 */
#include <stdio.h>

typedef enum { A, B, C, D, F } Grade;

typedef struct {
    int roll;
    char name[50];
    float marks;
    Grade grade;
} Student;

Grade getGrade(float marks) {
    if (marks >= 90) return A;
    if (marks >= 75) return B;
    if (marks >= 60) return C;
    if (marks >= 40) return D;
    return F;
}

char gradeLetter(Grade g) {
    switch (g) {
        case A: return 'A';
        case B: return 'B';
        case C: return 'C';
        case D: return 'D';
        default: return 'F';
    }
}

int main() {
    Student s[2];
    int i;

    for (i = 0; i < 2; i++) {
        printf("\nEnter details of student %d:\n", i + 1);

        printf("Roll: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Marks: ");
        scanf("%f", &s[i].marks);

        s[i].grade = getGrade(s[i].marks);
    }

    printf("\n----- Student Report -----\n");
    for (i = 0; i < 2; i++) {
        printf("\nStudent %d\n", i + 1);
        printf("Roll  : %d\n", s[i].roll);
        printf("Name  : %s\n", s[i].name);
        printf("Marks : %.2f\n", s[i].marks);
        printf("Grade : %c\n", gradeLetter(s[i].grade));
    }

    return 0;
}