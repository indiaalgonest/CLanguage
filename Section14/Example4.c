/* Section 14, Lecture 4 -  demo: Nested Structures & typedef
   Steps: 1 Type it (Address first, then Student)  2 Set values (s1.addr.city)
          3 Compile and run  4 Compare with the version without typedef
          5 Variations (a state member added to Address)
   Compile: gcc -Wall -Wextra lecture4_nested_typedef_demo.c -o demo
   Run:     ./demo */
#include <stdio.h>
#include <string.h>

/* ---------- WITH typedef: no 'struct' keyword needed when declaring ---------- */
typedef struct {
    char city[40];
    char state[40];          /* Step 5: the extra member added to Address */
    int pincode;
} Address;                   /* the inner structure must be defined first */

typedef struct {
    int roll;
    char name[50];
    Address addr;            /* nested structure */
} Student;

/* ---------- WITHOUT typedef: same idea, 'struct' written every time ---------- */
struct Addr2 {
    char city[40];
    int pincode;
};

struct Pupil {
    int roll;
    char name[50];
    struct Addr2 addr;
};

int main() {
    /* ===== Steps 1-3: nested structure with typedef ===== */
    Student s1;

    s1.roll = 101;
    strcpy(s1.name, "Rahul Sharma");
    strcpy(s1.addr.city, "Pune");            /* two dots: s1.addr.city */
    strcpy(s1.addr.state, "Maharashtra");
    s1.addr.pincode = 411001;

    printf("----- Student Information -----\n");
    printf("Roll    : %d\n", s1.roll);
    printf("Name    : %s\n", s1.name);
    printf("City    : %s\n", s1.addr.city);
    printf("State   : %s\n", s1.addr.state);
    printf("Pincode : %d\n", s1.addr.pincode);

    /* ===== Step 4: the same data WITHOUT typedef ===== */
    struct Pupil p1;                         /* 'struct' keyword required */

    p1.roll = 102;
    strcpy(p1.name, "Priya Singh");
    strcpy(p1.addr.city, "Delhi");
    p1.addr.pincode = 110001;

    printf("\n----- Without typedef -----\n");
    printf("%d %s, %s %d\n", p1.roll, p1.name, p1.addr.city, p1.addr.pincode);

    /* ===== Extra: initialize a nested structure with braces inside braces ===== */
    Student s2 = {103, "Amit Kumar", {"Mumbai", "Maharashtra", 400001}};

    printf("\n----- Nested initializer -----\n");
    printf("%d %s, %s, %s %d\n", s2.roll, s2.name,
           s2.addr.city, s2.addr.state, s2.addr.pincode);

    return 0;
}