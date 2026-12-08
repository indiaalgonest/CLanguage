/* Section 17, Lecture 2: Creating a Linked List  (demo for slide 15)
 *
 * Compile:  gcc -Wall -Wextra -o create_list lecture2_create_list_demo.c
 * Run:      ./create_list
 *
 * Displaying a list with a loop comes in the next lecture, so here the
 * values are read with head->data, head->next->data, and so on.
 * Freeing the nodes at the end only avoids a memory leak; it is covered
 * properly in a later lecture.
 */
#include <stdio.h>
#include <stdlib.h>

/* Defining a node */
struct Node {
    int data;              /* To store the value */
    struct Node *next;     /* Pointer to the next node */
};

/* The helper function: creates a node and returns its address */
struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*) malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

int main(void) {
    /* Step 1: an empty list */
    struct Node *head = NULL;
    printf("Step 1: empty list\n");
    printf("head is %s\n\n", head == NULL ? "NULL" : "not NULL");

    /* Step 2: the first node */
    struct Node *newNode = (struct Node*) malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    newNode->data = 10;
    newNode->next = NULL;
    head = newNode;
    printf("Step 2: first node\n");
    printf("head->data = %d\n", head->data);
    printf("head->next is %s\n\n", head->next == NULL ? "NULL" : "not NULL");
    free(head);
    head = NULL;

    /* Step 3: three nodes, the long method: 10 -> 20 -> 30 -> NULL */
    struct Node *temp = NULL;

    head = (struct Node*) malloc(sizeof(struct Node));      /* first node */
    if (head == NULL) return 1;
    head->data = 10;
    head->next = NULL;

    temp = (struct Node*) malloc(sizeof(struct Node));      /* second node */
    if (temp == NULL) return 1;
    temp->data = 20;
    temp->next = NULL;
    head->next = temp;

    temp = (struct Node*) malloc(sizeof(struct Node));      /* third node */
    if (temp == NULL) return 1;
    temp->data = 30;
    temp->next = NULL;
    head->next->next = temp;

    printf("Step 3: three nodes, long method\n");
    printf("%d %d %d\n", head->data, head->next->data, head->next->next->data);
    printf("last next is %s\n\n", head->next->next->next == NULL ? "NULL" : "not NULL");

    /* free the nodes of the long-method list */
    free(head->next->next);
    free(head->next);
    free(head);
    head = NULL;

    /* Step 4: the same list with createNode() */
    head = createNode(10);
    head->next = createNode(20);
    head->next->next = createNode(30);
    printf("Step 4: three nodes, createNode()\n");
    printf("%d %d %d\n", head->data, head->next->data, head->next->next->data);
    printf("last next is %s\n", head->next->next->next == NULL ? "NULL" : "not NULL");

    /* Step 5: clean up */
    free(head->next->next);
    free(head->next);
    free(head);
    return 0;
}