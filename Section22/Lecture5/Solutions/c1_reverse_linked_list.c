#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Reverse the list and return the new head. */
struct Node *reverseList(struct Node *head) {
    struct Node *prev = NULL;
    struct Node *curr = head;
    while (curr != NULL) {
        struct Node *next = curr->next;   /* 1. remember the rest of the list */
        curr->next = prev;                /* 2. point this node backwards     */
        prev = curr;                      /* 3. move prev forward             */
        curr = next;                      /* 4. move curr forward             */
    }
    return prev;                          /* prev is the old last node = new head */
}

/* ---- helpers for the demo ---- */
struct Node *build(const int *a, int n) {
    struct Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        struct Node *node = malloc(sizeof *node);
        node->data = a[i];
        node->next = NULL;
        if (head == NULL) head = node; else tail->next = node;
        tail = node;
    }
    return head;
}

void printList(const struct Node *p) {
    for (; p != NULL; p = p->next) printf("%d -> ", p->data);
    printf("NULL\n");
}

void freeList(struct Node *p) {
    while (p != NULL) {
        struct Node *next = p->next;
        free(p);
        p = next;
    }
}

int main(void) {
    int a5[] = {1, 2, 3, 4, 5}, a2[] = {1, 2}, a1[] = {1};
    struct Node *lists[] = {build(a5, 5), build(a2, 2), build(a1, 1), NULL};
    for (int i = 0; i < 4; i++) {
        printf("before: "); printList(lists[i]);
        lists[i] = reverseList(lists[i]);
        printf("after : "); printList(lists[i]);
        freeList(lists[i]);
    }
    return 0;
}
