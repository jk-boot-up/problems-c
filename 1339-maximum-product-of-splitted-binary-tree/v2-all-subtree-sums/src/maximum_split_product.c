#include "maximum_split_product.h"

#include "tree_node.h"
#include "util.h"
#include "vec.h"

/* Returns the sum of the subtree and adds the sums of all subtrees in it to the list. */
static int sum(const TreeNode *t, Vec *sums) {
    if (!t) return 0;
    int s = t->val + sum(t->left, sums) + sum(t->right, sums);
    vec_push(sums, s);
    return s;
}

int max_product(const TreeNode *root) {
    Vec sums = {0};
    long long total = sum(root, &sums), best = 0;
    for (int i = 0; i < sums.len; i++) best = lmax(best, sums.data[i] * (total - sums.data[i]));
    vec_free(&sums);
    return (int)(best % 1000000007);
}
