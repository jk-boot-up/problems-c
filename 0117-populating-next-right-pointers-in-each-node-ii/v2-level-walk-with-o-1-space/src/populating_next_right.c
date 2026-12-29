#include "populating_next_right.h"

Node *connect(Node *root) {
    for (Node *level_start = root; level_start; ) {
        Node dummy = {0}, *tail = &dummy; /* collects the next level */
        for (Node *n = level_start; n; n = n->next) {
            if (n->left) tail = tail->next = n->left;
            if (n->right) tail = tail->next = n->right;
        }
        level_start = dummy.next;
    }
    return root;
}
