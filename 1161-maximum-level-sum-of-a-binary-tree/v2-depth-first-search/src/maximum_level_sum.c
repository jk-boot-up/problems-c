#include "maximum_level_sum.h"

#include "tree_node.h"
#include "vec.h"

static void visit(const TreeNode *node, int depth, Vec *sums) {
    if (!node) return;
    if (depth == sums->len) vec_push(sums, 0);
    sums->data[depth] += node->val;
    visit(node->left, depth + 1, sums);
    visit(node->right, depth + 1, sums);
}

int max_level_sum(const TreeNode *root) {
    Vec sums = {0};
    visit(root, 0, &sums);
    int best = 0;
    for (int i = 1; i < sums.len; i++) {
        if (sums.data[i] > sums.data[best]) best = i;
    }
    vec_free(&sums);
    return best + 1;
}
