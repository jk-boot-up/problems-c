#include "all_elements_two_bst.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

static Vec inorder(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack), *cur = root;
    int size = 0;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        vec_push(&out, cur->val);
        cur = cur->right;
    }
    free(stack);
    return out;
}

Vec get_all_elements(const TreeNode *root1, const TreeNode *root2) {
    Vec a = inorder(root1), b = inorder(root2), out = {0};
    int i = 0, j = 0;
    while (i < a.len || j < b.len) {
        if (j == b.len || (i < a.len && a.data[i] <= b.data[j])) vec_push(&out, a.data[i++]);
        else vec_push(&out, b.data[j++]);
    }
    vec_free(&a);
    vec_free(&b);
    return out;
}
