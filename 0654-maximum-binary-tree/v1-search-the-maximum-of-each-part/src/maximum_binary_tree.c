#include "maximum_binary_tree.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *construct_maximum_binary_tree(const int *nums, int n) {
    if (n == 0) return NULL;
    int top = 0;
    for (int i = 1; i < n; i++) {
        if (nums[i] > nums[top]) top = i;
    }
    TreeNode *left = construct_maximum_binary_tree(nums, top);
    TreeNode *right = construct_maximum_binary_tree(nums + top + 1, n - top - 1);
    return tree_node(nums[top], left, right);
}
