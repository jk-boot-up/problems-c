#include "all_elements_two_bst.h"

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void collect(const TreeNode *node, Vec *all) {
    if (!node) return;
    vec_push(all, node->val);
    collect(node->left, all);
    collect(node->right, all);
}

Vec get_all_elements(const TreeNode *root1, const TreeNode *root2) {
    Vec all = {0};
    collect(root1, &all);
    collect(root2, &all);
    sort_ints(all.data, all.len);
    return all;
}
