/* Exercise 6: Search a Record in a Binary File
   Uses employees.dat created by Exercise 5.
   Compile: gcc -Wall -Wextra exercise6_search.c -o ex6 */
#include <stdio.h>

struct Employee {
    int id;
    char name[50];
    float salary;
};

int main() {
    struct Employee e;
    int id, found = 0;

    printf("Enter employee ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input\n");
        return 1;
    }

    FILE *fp = fopen("employees.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file! Run exercise 5 first.\n");
        return 1;
    }
    while (fread(&e, sizeof(struct Employee), 1, fp) == 1) {
        if (e.id == id) {
            printf("ID     : %d\n", e.id);
            printf("Name   : %s\n", e.name);
            printf("Salary : %.2f\n", e.salary);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("Employee not found\n");
    }
    return 0;
}
