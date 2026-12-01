// Define structure Declare Fill and Print
#include <stdio.h>
#include <string.h>
//Define structure
struct Student{
    int roll;
    char name[50];
    float marks;
};
//Define with declaration
struct Teacher{
    int id;
    char name[50];
} t1,t2;
//Typedef
typedef struct 
{
    int code;
    char title[10];
} Course;
int main()
{
    struct Student s1;
    s1.roll=101;
    strcpy(s1.name,"Rahul");
    s1.marks=89.5;
    printf("Here is our output:\n");
    printf("Roll  : %d\n", s1.roll);
    printf("Name  : %s\n", s1.name);
    printf("Marks : %.1f\n\n", s1.marks);
    return 0;
}