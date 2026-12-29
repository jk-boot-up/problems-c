#include "delete_node_in_bst.h"

#include <stdlib.h>

#include "tree_node.h"
#include "vec.h"

static void collect(const TreeNode *node, int key, Vec *values) {
    if (!node) return;
    collect(node->left, key, values);
    if (node->val != key) vec_push(values, node->val);
    collect(node->right, key, values);
}

static TreeNode *build(const int *values, int from, int end) {
    if (from == end) return NULL;
    int middle = from + (end - from) / 2;
    return tree_node(values[middle], build(values, from, middle), build(values, middle + 1, end));
}

TreeNode *delete_node(TreeNode *root, int key) {
    Vec values = {0};
    collect(root, key, &values);
    tree_free(root);
    TreeNode *rebuilt = build(values.data, 0, values.len);
    vec_free(&values);
    return rebuilt;
}
