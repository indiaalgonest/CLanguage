/* Exercise 4: Copy the content of one file to another
   Compile: gcc -Wall -Wextra exercise4_copy.c -o ex4 */
#include <stdio.h>

int main() {
    char src[100], dest[100];
    int ch;

    printf("Enter source file name: ");
    scanf("%99s", src);
    printf("Enter destination file name: ");
    scanf("%99s", dest);

    FILE *in = fopen(src, "rb");
    if (in == NULL) {
        printf("Error opening source file!\n");
        return 1;
    }
    FILE *out = fopen(dest, "wb");
    if (out == NULL) {
        printf("Error opening destination file!\n");
        fclose(in);
        return 1;
    }

    while ((ch = fgetc(in)) != EOF) {
        fputc(ch, out);
    }
    fclose(in);
    fclose(out);
    printf("File copied successfully.\n");
    return 0;
}
