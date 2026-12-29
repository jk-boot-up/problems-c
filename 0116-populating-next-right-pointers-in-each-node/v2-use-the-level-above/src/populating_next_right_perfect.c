#include "populating_next_right_perfect.h"

void connect(Node *root) {
    for (Node *leftmost = root; leftmost && leftmost->left; leftmost = leftmost->left) {
        for (Node *n = leftmost; n; n = n->next) {
            n->left->next = n->right;
            if (n->next) n->right->next = n->next->left;
        }
    }
}
