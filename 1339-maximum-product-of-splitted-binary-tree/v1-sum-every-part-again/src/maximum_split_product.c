#include "maximum_split_product.h"

#include "tree_node.h"
#include "util.h"

static long long sum(const TreeNode *t) { return t ? t->val + sum(t->left) + sum(t->right) : 0; }

static void visit(const TreeNode *t, long long total, long long *best) {
    if (!t) return;
    long long part = sum(t);
    *best = lmax(*best, part * (total - part));
    visit(t->left, total, best);
    visit(t->right, total, best);
}

int max_product(const TreeNode *root) {
    long long best = 0;
    visit(root, sum(root), &best);
    return (int)(best % 1000000007);
}
