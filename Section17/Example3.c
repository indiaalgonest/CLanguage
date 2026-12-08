/* Section 17, Lecture 4: Insert Operations (Begin, End, Position)
 
 *
 * Compile:  gcc -Wall -Wextra -o insert_demo lecture4_insert_demo.c
 * Run:      ./insert_demo
 *
 * Notes:
 *  - The lecture script has a typo in the for loop of insertAtPosition
 *    (a missing semicolon after "temp != NULL"). It is fixed here.
 *  - insertAtPosition rejects position < 1. Without that check, position 0
 *    or a negative number would wrongly insert after the first node (step 4).
 *  - Step 5 shows the two link updates in the WRONG order. The display there
 *    is capped, because the list would otherwise loop forever.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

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

void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = head;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* 1. Insert at the beginning: O(1) */
struct Node* insertAtBeginning(struct Node *head, int value) {
    struct Node *newNode = createNode(value);
    newNode->next = head;               /* new node points to the old first node */
    head = newNode;                     /* head now points to the new node */
    return head;                        /* head changed, so return it */
}

/* 2. Insert at the end: needs a traversal */
struct Node* insertAtEnd(struct Node *head, int value) {
    struct Node *newNode = createNode(value);

    if (head == NULL) {                 /* empty list: the new node is the list */
        return newNode;
    }

    struct Node *temp = head;
    while (temp->next != NULL) {        /* stop ON the last node */
        temp = temp->next;
    }
    temp->next = newNode;

    return head;
}

/* 3. Insert at a position (the first node is position 1) */
struct Node* insertAtPosition(struct Node *head, int value, int position) {
    if (position < 1) {
        printf("Invalid position\n");
        return head;
    }

    struct Node *newNode = createNode(value);

    if (position == 1) {
        newNode->next = head;
        return newNode;
    }

    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;              /* walk to the node just before the position */
    }

    if (temp == NULL) {
        printf("Position out of range\n");
        free(newNode);
        return head;
    }

    newNode->next = temp->next;         /* first: new node takes over the rest */
    temp->next = newNode;               /* then: the previous node points to it */

    return head;
}

/* Step 4 (mistake): the script's version WITHOUT the position < 1 check */
struct Node* insertAtPositionNoGuard(struct Node *head, int value, int position) {
    struct Node *newNode = createNode(value);
    if (position == 1) {
        newNode->next = head;
        return newNode;
    }
    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) {
        printf("Position out of range\n");
        free(newNode);
        return head;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

/* Step 5 (mistake): the two link updates in the wrong order */
struct Node* insertWrongOrder(struct Node *head, int value, int position) {
    struct Node *newNode = createNode(value);
    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++)
        temp = temp->next;
    temp->next = newNode;               /* WRONG: link the previous node first ... */
    newNode->next = temp->next;         /* ... and now temp->next is newNode itself */
    return head;
}

/* A display that stops after "limit" nodes, so a broken list cannot loop forever */
static void displayCapped(struct Node *head, int limit) {
    printf("Linked List: ");
    int shown = 0;
    for (struct Node *p = head; p != NULL && shown < limit; p = p->next, shown++)
        printf("%d -> ", p->data);
    if (shown == limit)
        printf("... (stopped after %d nodes: the list never reaches NULL)\n", limit);
    else
        printf("NULL\n");
}

static void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void) {
    struct Node *head = NULL;

    /* Step 1: insert at the beginning */
    printf("Step 1: insert at the beginning\n");
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    printf("Before: ");
    display(head);
    head = insertAtBeginning(head, 10);
    printf("After inserting 10: ");
    display(head);
    printf("\n");
    freeList(head);

    /* Step 2: insert at the end, including the empty list */
    printf("Step 2: insert at the end\n");
    head = NULL;
    display(head);
    head = insertAtEnd(head, 30);
    printf("After inserting 30 into the empty list: ");
    display(head);
    head = insertAtBeginning(head, 20);
    head = insertAtBeginning(head, 10);
    printf("Before: ");
    display(head);
    head = insertAtEnd(head, 40);
    printf("After inserting 40 at the end: ");
    display(head);
    printf("\n");

    /* Step 3: insert at a position */
    printf("Step 3: insert at a position\n");
    head = insertAtPosition(head, 25, 3);
    printf("After inserting 25 at position 3: ");
    display(head);
    head = insertAtPosition(head, 5, 1);
    printf("After inserting 5 at position 1: ");
    display(head);
    head = insertAtPosition(head, 50, 7);       /* the list has 6 nodes: position 7 = the end */
    printf("After inserting 50 at position 7: ");
    display(head);
    head = insertAtPosition(head, 99, 20);
    printf("After inserting 99 at position 20: ");
    display(head);
    head = insertAtPosition(head, 99, 0);
    printf("After inserting 99 at position 0: ");
    display(head);
    printf("\n");
    freeList(head);

    /* Step 4: no guard for position < 1 */
    printf("Step 4: position 0 without the position < 1 check (mistake)\n");
    head = insertAtEnd(NULL, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    printf("Before: ");
    display(head);
    head = insertAtPositionNoGuard(head, 99, 0);
    printf("After inserting 99 at position 0: ");
    display(head);
    printf("\n");
    freeList(head);

    /* Step 5: wrong link order */
    printf("Step 5: links updated in the wrong order (mistake)\n");
    head = insertAtEnd(NULL, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    struct Node *n30 = head->next->next;        /* keep 30: the wrong order will lose it */
    head = insertWrongOrder(head, 25, 3);
    printf("After inserting 25 at position 3: ");
    displayCapped(head, 8);
    printf("Node 30 is no longer reachable from head.\n");

    /* Clean up by hand: 25 points to itself, so break that cycle first */
    struct Node *n25 = head->next->next;
    n25->next = NULL;
    free(n25);
    free(n30);
    free(head->next);
    free(head);
    return 0;
}