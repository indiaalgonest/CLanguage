/* Section 14, Lecture 2 -demo: Accessing Structure Members
   Steps: 1 Type it (dot operators)  2 Compile  3 Run  4 Check output
          5 Variations (initializers instead of scanf)
   Compile: gcc -std=c99 -Wall -Wextra lecture2_members_demo.c -o demo
            (-std=c99 or newer is needed for designated initializers)
   Run:     ./demo
   Suggested input: 101, Rahul Sharma, 92.5 */
#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    /* ---------- Steps 1-4: input with scanf, output with printf ---------- */
    struct Student s1;

    printf("Enter roll number: ");
    scanf("%d", &s1.roll);              /* & for int and float members */

    printf("Enter name: ");
    scanf(" %[^\n]", s1.name);          /* no & for a char array; the leading
                                           space skips the leftover newline */

    printf("Enter marks: ");
    scanf("%f", &s1.marks);

    printf("\n----- Student Details -----\n");
    printf("Roll  : %d\n", s1.roll);
    printf("Name  : %s\n", s1.name);
    printf("Marks : %.2f\n", s1.marks);

    /* ---------- Step 5: variations - three ways to initialize ---------- */
    printf("\n----- Initialization methods -----\n");

    /* Method 1: member by member with the dot operator */
    struct Student a;
    a.roll = 101;
    strcpy(a.name, "Amit");
    a.marks = 88.0;

    /* Method 2: at declaration, values in member order */
    struct Student b = {101, "Amit", 88.0};

    /* Method 3: designated initialization (C99 and later) */
    struct Student c = {
        .roll  = 101,
        .name  = "Amit",
        .marks = 88.0
    };

    printf("Method 1: %d %s %.2f\n", a.roll, a.name, a.marks);
    printf("Method 2: %d %s %.2f\n", b.roll, b.name, b.marks);
    printf("Method 3: %d %s %.2f\n", c.roll, c.name, c.marks);

    /* Members left out of a designated initializer become zero */
    struct Student d = { .marks = 75.5 };
    printf("Only marks given: roll=%d name=[%s] marks=%.2f\n",
           d.roll, d.name, d.marks);

    return 0;
}