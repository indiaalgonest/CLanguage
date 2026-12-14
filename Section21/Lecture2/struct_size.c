#include<stdio.h>
#include<stddef.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main(void) {
    struct Student students[100];
    printf("sizeof(struct Student) = %zu\n", sizeof(struct Student));
    printf("offset of roll  = %zu\n", offsetof(struct Student, roll));
    printf("offset of name  = %zu\n", offsetof(struct Student, name));
    printf("offset of marks = %zu\n", offsetof(struct Student, marks));
    printf("sizeof(students) = %zu bytes (100 students)\n", sizeof(students));
    return 0;
}