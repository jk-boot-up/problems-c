#include "maximum_width.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

/* Positions are unsigned: in a very deep tree they wrap around, but the differences on a level stay correct. */
typedef struct {
    unsigned long long *first; /* position of the first node on each level */
    int levels;
    unsigned long long widest;
} Search;

static void visit(const TreeNode *node, int depth, unsigned long long position, Search *s) {
    if (!node) return;
    if (depth == s->levels) s->first[s->levels++] = position;
    unsigned long long width = position - s->first[depth] + 1;
    if (width > s->widest) s->widest = width;
    visit(node->left, depth + 1, 2 * position, s);
    visit(node->right, depth + 1, 2 * position + 1, s);
}

int width_of_binary_tree(const TreeNode *root) {
    Search s = {.first = xmalloc((size_t)tree_size(root) * sizeof *s.first)};
    visit(root, 0, 0, &s);
    free(s.first);
    return (int)s.widest;
}
