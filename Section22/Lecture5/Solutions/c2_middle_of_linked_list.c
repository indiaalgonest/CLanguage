#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Slow moves 1 step, fast moves 2 steps. When fast ends, slow is in the middle.
   For an even length this gives the SECOND middle node. */
struct Node *middleNode(struct Node *head) {
    struct Node *slow = head;
    struct Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

struct Node *build(int n) {                /* list 1 -> 2 -> ... -> n */
    struct Node *head = NULL;
    for (int v = n; v >= 1; v--) {
        struct Node *node = malloc(sizeof *node);
        node->data = v;
        node->next = head;
        head = node;
    }
    return head;
}

void freeList(struct Node *p) {
    while (p != NULL) {
        struct Node *next = p->next;
        free(p);
        p = next;
    }
}

int main(void) {
    int sizes[] = {5, 6, 1, 2, 7};
    for (int i = 0; i < 5; i++) {
        struct Node *head = build(sizes[i]);
        struct Node *mid = middleNode(head);
        printf("list 1..%d -> middle = %d\n", sizes[i], mid->data);
        freeList(head);
    }
    return 0;
}
