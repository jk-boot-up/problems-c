#include "duplicate_subtrees.h"

#include <stdio.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"

typedef struct {
    StrMap numbers; /* number of the left child, value and number of the right child -> number of this kind */
    HashMap seen;   /* number -> how often it occurs */
    const TreeNode **out;
    int size;
} State;

/* Returns the number of a subtree. */
static int number_of(const TreeNode *node, State *s) {
    if (!node) return 0;
    char key[40];
    int left = number_of(node->left, s), right = number_of(node->right, s);
    snprintf(key, sizeof key, "%d,%d,%d", left, node->val, right);
    long long *number = smap_at(&s->numbers, key);
    if (*number == 0) *number = s->numbers.map.size;
    if (++*map_at(&s->seen, *number) == 2) s->out[s->size++] = node;
    return (int)*number;
}

const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count) {
    State s = {.out = xmalloc(((size_t)tree_size(root) + 1) * sizeof *s.out)};
    number_of(root, &s);
    smap_free(&s.numbers);
    map_free(&s.seen);
    *count = s.size;
    return s.out;
}
