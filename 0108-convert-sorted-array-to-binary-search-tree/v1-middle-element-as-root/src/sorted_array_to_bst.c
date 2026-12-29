#include "sorted_array_to_bst.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *sorted_array_to_bst(const int *nums, int n) {
    if (n == 0) return NULL;
    int mid = (n - 1) / 2;
    return tree_node(nums[mid], sorted_array_to_bst(nums, mid), sorted_array_to_bst(nums + mid + 1, n - mid - 1));
}
