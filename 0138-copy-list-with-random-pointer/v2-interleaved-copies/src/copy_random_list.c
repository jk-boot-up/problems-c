#include "copy_random_list.h"

#include <stdlib.h>

Node *copy_random_list(Node *head) {
    for (Node *n = head; n; n = n->next->next) { /* A -> A' -> B -> B' */
        Node *copy = malloc(sizeof *copy);
        *copy = (Node){n->val, n->next, NULL};
        n->next = copy;
    }
    for (Node *n = head; n; n = n->next->next) {
        n->next->random = n->random ? n->random->next : NULL;
    }
    Node dummy = {0}, *tail = &dummy;
    for (Node *n = head; n; n = n->next) { /* take the two lists apart */
        tail->next = n->next;
        tail = tail->next;
        n->next = tail->next;
    }
    return dummy.next;
}
