/* Exercise 3: Nested Structure - Address inside Person
   Compile: gcc -Wall -Wextra exercise3_nested.c -o ex3 */
#include <stdio.h>

struct Address {
    char city[50];
    int pincode;
};

struct Person {
    char name[50];
    int age;
    struct Address address;
};

int main() {
    struct Person p1;

    printf("Enter name: ");
    scanf(" %[^\n]", p1.name);

    printf("Enter age: ");
    scanf("%d", &p1.age);

    printf("Enter city: ");
    scanf(" %[^\n]", p1.address.city);

    printf("Enter pincode: ");
    scanf("%d", &p1.address.pincode);

    printf("\n----- Person Details -----\n");
    printf("Name    : %s\n", p1.name);
    printf("Age     : %d\n", p1.age);
    printf("City    : %s\n", p1.address.city);
    printf("Pincode : %d\n", p1.address.pincode);

    return 0;
}

