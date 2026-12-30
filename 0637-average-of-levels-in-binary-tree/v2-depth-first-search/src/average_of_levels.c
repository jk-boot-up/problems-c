#include "average_of_levels.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    double sum;
    int nodes;
} Level;

static void visit(const TreeNode *node, int depth, Level *levels, int *count) {
    if (!node) return;
    if (depth == *count) ++*count;
    levels[depth].sum += node->val;
    levels[depth].nodes++;
    visit(node->left, depth + 1, levels, count);
    visit(node->right, depth + 1, levels, count);
}

double *average_of_levels(const TreeNode *root, int *out_n) {
    Level *levels = xcalloc((size_t)tree_size(root), sizeof *levels);
    int count = 0;
    visit(root, 0, levels, &count);
    double *out = xmalloc((size_t)count * sizeof *out);
    for (int i = 0; i < count; i++) out[i] = levels[i].sum / levels[i].nodes;
    free(levels);
    *out_n = count;
    return out;
}
