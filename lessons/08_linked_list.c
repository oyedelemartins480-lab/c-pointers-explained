// Pointers to pointers sound scary. Here is why they're worth it.
//
// Removing a node means changing the arrow that points AT it. For the first node
// that arrow is `head`; for the rest it is some node's `next`. Keep a pointer to
// the arrow itself and both cases become the same.
//
//   head --> [10] --> [20] --> [30] --> NULL
//        ^         ^
//        link      link, one step later
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

static int push(Node **head, int value) {
    Node *n = malloc(sizeof *n);
    if (!n) return 0;
    *n = (Node){value, *head};
    *head = n;  // changes the caller's head, so we need its address
    return 1;
}

static void remove_value(Node **link, int value) {
    while (*link && (*link)->value != value) link = &(*link)->next;
    if (*link) {
        Node *dead = *link;
        *link = dead->next;  // re-point the arrow. No "is it the first?" needed.
        free(dead);
    }
}

static void print(const Node *n) {
    for (; n; n = n->next) printf("%d -> ", n->value);
    printf("NULL\n");
}

int main(void) {
    Node *head = NULL;
    for (int v = 30; v > 0; v -= 10) push(&head, v);

    print(head);
    remove_value(&head, 20);  // from the middle
    print(head);
    remove_value(&head, 10);  // the first one, same code
    print(head);

    while (head) remove_value(&head, head->value);
    print(head);
    return 0;
}
