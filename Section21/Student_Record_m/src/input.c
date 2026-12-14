#include <stdio.h>
#include <string.h>
#include "input.h"

int readLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;                                   /* end of input */
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;                                     /* line too long: discard the rest */
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

int readInt(const char *prompt, int *out) {
    char line[64];
    char extra;
    for (;;) {
        printf("%s", prompt);
        if (!readLine(line, sizeof line)) return 0;
        if (sscanf(line, "%d %c", out, &extra) == 1) return 1;
        printf("Please enter a whole number.\n");
    }
}

int readFloat(const char *prompt, float *out) {
    char line[64];
    char extra;
    for (;;) {
        printf("%s", prompt);
        if (!readLine(line, sizeof line)) return 0;
        if (sscanf(line, "%f %c", out, &extra) == 1) return 1;
        printf("Please enter a number.\n");
    }
}
