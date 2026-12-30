#include "remove_duplicates.h"

#include <stdlib.h>

#include "alloc.h"

/* An unbalanced binary search tree would degrade on sorted input, so the set is a treap: random priorities balance it. */
typedef struct Node {
    int val;
    int priority;
    struct Node *left, *right;
} Node;

static Node *insert(Node *t, int val) {
    if (!t) {
        t = xcalloc(1, sizeof *t);
        t->val = val;
        t->priority = rand();
    } else if (val < t->val) {
        t->left = insert(t->left, val);
        if (t->left->priority > t->priority) { /* rotate right */
            Node *l = t->left;
            t->left = l->right;
            l->right = t;
            return l;
        }
    } else if (val > t->val) {
        t->right = insert(t->right, val);
        if (t->right->priority > t->priority) { /* rotate left */
            Node *r = t->right;
            t->right = r->left;
            r->left = t;
            return r;
        }
    }
    return t; /* an equal value is already in the set */
}

/* Writes the values in order and frees the tree. */
static int drain(Node *t, int *out, int k) {
    if (!t) return k;
    k = drain(t->left, out, k);
    out[k++] = t->val;
    k = drain(t->right, out, k);
    free(t);
    return k;
}

int remove_duplicates(int *nums, int n) {
    Node *unique = NULL;
    for (int i = 0; i < n; i++) unique = insert(unique, nums[i]);
    return drain(unique, nums, 0);
}
