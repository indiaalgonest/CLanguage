/* Exercise 5: Store and Read a Structure using a Binary File
   Write 3 employees into employees.dat, then read and display all records.
   (Exercise 6 uses employees.dat, so run this first.)
   Compile: gcc -Wall -Wextra exercise5_binary_employees.c -o ex5 */
#include <stdio.h>

struct Employee {
    int id;
    char name[50];
    float salary;
};

int main() {
    struct Employee emp[3] = {
        {1, "Asha Rao",     50000.0},
        {2, "Vikram Singh", 62000.5},
        {3, "Meera Iyer",   45000.0}
    };
    struct Employee e;

    FILE *fp = fopen("employees.dat", "wb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    if (fwrite(emp, sizeof(struct Employee), 3, fp) != 3) {
        printf("Write failed!\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);
    printf("3 records written.\n\n");

    fp = fopen("employees.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    printf("%-4s %-15s %s\n", "ID", "Name", "Salary");
    while (fread(&e, sizeof(struct Employee), 1, fp) == 1) {
        printf("%-4d %-15s %.2f\n", e.id, e.name, e.salary);
    }
    fclose(fp);
    return 0;
}
