#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

/* Each function returns 1 on success and 0 at end of input. */
int readLine(char *buf, size_t size);
int readInt(const char *prompt, int *out);
int readFloat(const char *prompt, float *out);

#endif
