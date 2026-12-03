/* Exercise 3: Count Characters, Words and Lines in a text file
   Compile: gcc -Wall -Wextra exercise3_count.c -o ex3 */
#include <stdio.h>
#include <ctype.h>

int main() {
    char filename[100];
    int ch, last = '\n';
    long chars = 0, words = 0, lines = 0;
    int inWord = 0;

    printf("Enter file name: ");
    scanf("%99s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF) {
        chars++;
        if (ch == '\n') lines++;
        if (isspace(ch)) {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            words++;                     /* a new word starts here */
        }
        last = ch;
    }
    if (chars > 0 && last != '\n') lines++;   /* last line without a newline */
    fclose(fp);

    printf("Characters: %ld\n", chars);
    printf("Words     : %ld\n", words);
    printf("Lines     : %ld\n", lines);
    return 0;
}
