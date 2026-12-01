/* Section 14, Lecture 3 -demo: Arrays of Structures
   Steps: 1 Type it  2 Compile  3 Run  4 Check output  5 Variations
   Compile: gcc -Wall -Wextra lecture3_array_of_structs_demo.c -o demo
   Run:     ./demo
   Suggested input: 101 Rahul Sharma 89.5 / 102 Priya Singh 92 / 103 Amit Kumar 78.25
   Variation (step 5): change SIZE from 3 to 5. Both loops and the printed
   count follow automatically, because they all use SIZE. */
#include <stdio.h>
#include <string.h>

#define SIZE 3

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    struct Student students[SIZE];     /* an array of SIZE Student records */
    int i;

    /* ---------- Taking input: students[i].member ---------- */
    for (i = 0; i < SIZE; i++) {
        printf("\nEnter details of student %d:\n", i + 1);

        printf("Roll number: ");
        scanf("%d", &students[i].roll);        /* & for int and float */

        printf("Name: ");
        scanf(" %[^\n]", students[i].name);    /* no & for the char array */

        printf("Marks: ");
        scanf("%f", &students[i].marks);
    }

    /* ---------- Displaying output ---------- */
    printf("\n----- Student Details -----\n");
    for (i = 0; i < SIZE; i++) {
        printf("\nStudent %d\n", i + 1);
        printf("Roll  : %d\n", students[i].roll);
        printf("Name  : %s\n", students[i].name);
        printf("Marks : %.2f\n", students[i].marks);
    }

    /* ---------- Extras for the demonstration ---------- */
    printf("\nsizeof(struct Student) = %zu bytes\n", sizeof(struct Student));
    printf("sizeof(students)       = %zu bytes (%zu elements)\n",
           sizeof(students), sizeof(students) / sizeof(students[0]));

    /* Index right up to SIZE - 1. students[SIZE] would be out of range:
       it compiles without an error, but the behavior is undefined. */
    printf("Last record: students[%d].name = %s\n", SIZE - 1, students[SIZE - 1].name);

    return 0;
}