/* Exercise 1: Write and Read a Text File
   Take a name and age, save them in info.txt, then read and display the file.
   Compile: gcc -Wall -Wextra exercise1_write_read.c -o ex1 */
#include <stdio.h>

int main() {
    char name[50];
    int age;
    char line[100];

    printf("Enter name: ");
    scanf(" %49[^\n]", name);           /* a name may contain spaces */
    printf("Enter age: ");
    scanf("%d", &age);

    FILE *fp = fopen("info.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "Name: %s\n", name);
    fprintf(fp, "Age: %d\n", age);
    fclose(fp);

    fp = fopen("info.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    printf("\nContents of info.txt:\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
    return 0;
}
