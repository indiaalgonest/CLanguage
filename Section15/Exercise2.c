/* Exercise 2: Append Data to a File
   Keep taking student names and append each to students.txt until "stop" is entered.
   Compile: gcc -Wall -Wextra exercise2_append.c -o ex2 */
#include <stdio.h>
#include <string.h>

int main() {
    char name[50];

    FILE *fp = fopen("students.txt", "a");      /* "a" keeps the old names */
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Enter student names (type stop to finish)\n");
    while (1) {
        printf("Name: ");
        if (fgets(name, sizeof(name), stdin) == NULL) break;   /* end of input */
        name[strcspn(name, "\n")] = '\0';                      /* remove the newline */
        if (strcmp(name, "stop") == 0) break;
        fprintf(fp, "%s\n", name);
    }
    fclose(fp);
    printf("Names saved in students.txt\n");
    return 0;
}
