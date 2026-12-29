#include "flatten_multilevel_list.h"

#include <stdlib.h>

Node *flatten(Node *head) {
    for (Node *at = head; at; at = at->next) {
        if (!at->child) continue;
        Node *tail = at->child;
        while (tail->next) tail = tail->next;
        tail->next = at->next;
        if (at->next) at->next->prev = tail;
        at->next = at->child;
        at->child->prev = at;
        at->child = NULL;
    }
    return head;
}
