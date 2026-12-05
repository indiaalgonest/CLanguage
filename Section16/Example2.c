/* Section 16, Lecture 2: How Recursion Works (Call Stack)  (demo for slide 15)
 *
 * Compile:  gcc -Wall -Wextra -o callstack_demo lecture2_callstack_demo.c
 * Run:      ./callstack_demo            (steps 1 to 4)
 *           ./callstack_demo overflow   (step 5: no base case, stack overflow)
 *
 * Compile WITHOUT optimization (the default). With -O2 the compiler may turn
 * the tail call into a loop, and then no stack frames pile up.
 * The addresses and the overflow depth depend on your system.
 */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#ifndef _WIN32
#include <signal.h>
#include <unistd.h>
#endif

/* Step 1: the function from the lecture. */
void fun(int n) {
    if (n == 0)
        return;
    printf("%d ", n);
    fun(n - 1);
}

/* Step 2: each call has its own copy of n, at its own address. */
static uintptr_t lastAddr = 0;
void showCopies(int n) {
    uintptr_t addr = (uintptr_t)&n;
    if (lastAddr != 0)
        printf("fun(%d): own n, %ld bytes below the previous frame's n\n",
               n, (long)(lastAddr - addr));
    else
        printf("fun(%d): first frame\n", n);
    lastAddr = addr;
    if (n == 0)
        return;
    showCopies(n - 1);
}

/* Step 3: trace the stack growing and shrinking. */
static int depth = 0, maxDepth = 0;
void trace(int n) {
    depth++;
    if (depth > maxDepth) maxDepth = depth;
    printf("%*senter fun(%d)  [stack depth %d]\n", (depth - 1) * 2, "", n, depth);
    if (n != 0)
        trace(n - 1);
    printf("%*sleave fun(%d)\n", (depth - 1) * 2, "", n);
    depth--;
}

/* Step 4: print AFTER the call, on the way back up. */
void funUp(int n) {
    if (n == 0)
        return;
    funUp(n - 1);
    printf("%d ", n);
}

/* Step 5: no base case. On Linux/macOS a signal handler (running on its own
 * stack) reports the depth. On Windows the program simply crashes. */
static volatile long overflowDepth = 0;
#ifndef _WIN32
static void onCrash(int sig) {
    (void)sig;
    char buf[80];
    int len = snprintf(buf, sizeof buf,
                       "\nStack overflow after about %ld calls\n", overflowDepth);
    if (write(1, buf, (size_t)len) < 0) { /* nothing more to do */ }
    _exit(1);
}
#endif
void forever(int n) {
    overflowDepth = n;
    forever(n + 1);
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "overflow") == 0) {
#ifndef _WIN32
        static char altstack[65536];
        stack_t ss = { altstack, 0, sizeof altstack };
        sigaltstack(&ss, NULL);
        struct sigaction sa;
        memset(&sa, 0, sizeof sa);
        sa.sa_handler = onCrash;
        sa.sa_flags = SA_ONSTACK;
        sigaction(SIGSEGV, &sa, NULL);
#endif
        printf("Step 5: no base case\n");
        fflush(stdout);
        forever(1);
        return 0;
    }

    printf("Step 1: fun(3)\n");
    fun(3);
    printf("\n\n");

    printf("Step 2: a separate n in every frame\n");
    showCopies(3);
    printf("\n");

    printf("Step 3: trace of fun(3)\n");
    trace(3);
    printf("Deepest the stack got: %d frames (plus main)\n\n", maxDepth);

    printf("Step 4: print on the way back up\n");
    funUp(3);
    printf("\n\nRun with the word overflow to see step 5.\n");
    return 0;
}