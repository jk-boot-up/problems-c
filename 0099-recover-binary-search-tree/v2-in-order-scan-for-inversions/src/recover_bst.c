#include "recover_bst.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

void recover_tree(TreeNode *root) {
    TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    TreeNode *first = NULL, *second = NULL, *before = NULL, *cur = root;
    int size = 0;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        if (before && cur->val < before->val) {
            if (!first) first = before;
            second = cur;
        }
        before = cur;
        cur = cur->right;
    }
    swap_int(&first->val, &second->val);
    free(stack);
}
