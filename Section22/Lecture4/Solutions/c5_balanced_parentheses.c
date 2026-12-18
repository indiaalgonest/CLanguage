#include <stdio.h>
#include <stdlib.h>

/* Return 1 if every bracket is closed in the right order. */
int isBalanced(const char *s) {
    int len = 0;
    while (s[len] != '\0') len++;

    char *stack = malloc(len + 1);         /* at most len open brackets */
    if (stack == NULL) return 0;
    int top = 0;                           /* number of items on the stack */

    for (int i = 0; i < len; i++) {
        char c = s[i];
        if (c == '(' || c == '{' || c == '[') {
            stack[top++] = c;              /* push an opening bracket */
        } else {
            if (top == 0) { free(stack); return 0; }   /* nothing to match */
            char open = stack[--top];      /* pop */
            if ((c == ')' && open != '(') ||
                (c == '}' && open != '{') ||
                (c == ']' && open != '[')) {
                free(stack);
                return 0;                  /* wrong type */
            }
        }
    }
    free(stack);
    return top == 0;                       /* anything left open is invalid */
}

int main(void) {
    const char *tests[] = {"({[]})", "([)]", "", "(", "]", "{[()]}()", "((("};
    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++)
        printf("\"%s\" -> %s\n", tests[i], isBalanced(tests[i]) ? "Valid" : "Invalid");
    return 0;
}
