/* Exercise 6: Enum Department
   Compile: gcc -Wall -Wextra exercise6_enum.c -o ex6 */
#include <stdio.h>

enum Department { HR, IT, Finance, Marketing };

int main() {
    int choice;
    enum Department dept;

    printf("Enter department (0=HR, 1=IT, 2=Finance, 3=Marketing): ");
    if (scanf("%d", &choice) != 1 || choice < HR || choice > Marketing) {
        printf("Invalid department number\n");
        return 1;
    }

    dept = (enum Department) choice;

    switch (dept) {
        case HR:        printf("Department: HR\n");        break;
        case IT:        printf("Department: IT\n");        break;
        case Finance:   printf("Department: Finance\n");   break;
        case Marketing: printf("Department: Marketing\n"); break;
    }

    return 0;
}
