#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Floyd's cycle detection: O(n) time, O(1) memory.
   Fast runs twice as quickly as slow. In a cycle, fast catches slow. */
int hasCycle(struct Node *head) {
    struct Node *slow = head;
    struct Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }
    return 0;                              /* fast reached the end: no cycle */
}

/* Simple way, O(n) extra memory: remember every node we have seen. */
int hasCycleSeen(struct Node *head, struct Node **seen) {
    int count = 0;
    for (struct Node *p = head; p != NULL; p = p->next) {
        for (int i = 0; i < count; i++)
            if (seen[i] == p) return 1;
        seen[count++] = p;
    }
    return 0;
}

struct Node *build(int n) {
    struct Node *head = NULL;
    for (int v = n; v >= 1; v--) {
        struct Node *node = malloc(sizeof *node);
        node->data = v;
        node->next = head;
        head = node;
    }
    return head;
}

struct Node *nth(struct Node *head, int n) {   /* node number n, starting at 1 */
    while (--n > 0) head = head->next;
    return head;
}

struct Node *last(struct Node *head) {
    while (head->next != NULL) head = head->next;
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
    struct Node *seen[100];

    struct Node *a = build(5);                           /* 1->2->3->4->5->NULL */
    printf("1->2->3->4->5->NULL     : %s (seen-method: %s)\n",
           hasCycle(a) ? "cycle" : "no cycle", hasCycleSeen(a, seen) ? "cycle" : "no cycle");
    freeList(a);

    struct Node *b = build(5);
    struct Node *tail = last(b);
    tail->next = nth(b, 2);                              /* 5 links back to 2 */
    printf("5 links back to 2       : %s (seen-method: %s)\n",
           hasCycle(b) ? "cycle" : "no cycle", hasCycleSeen(b, seen) ? "cycle" : "no cycle");
    tail->next = NULL;                                   /* break the cycle before free */
    freeList(b);

    struct Node *c = build(1);
    c->next = c;                                         /* a node linked to itself */
    printf("1 links to itself       : %s (seen-method: %s)\n",
           hasCycle(c) ? "cycle" : "no cycle", hasCycleSeen(c, seen) ? "cycle" : "no cycle");
    c->next = NULL;
    freeList(c);

    printf("empty list              : %s\n", hasCycle(NULL) ? "cycle" : "no cycle");
    return 0;
}
