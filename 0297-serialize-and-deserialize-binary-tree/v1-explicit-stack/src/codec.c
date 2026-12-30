#include "codec.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

char *serialize(const TreeNode *root) {
    StrBuf out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *node = stack[--size];
        if (out.len > 0) sb_char(&out, ',');
        if (!node) {
            sb_char(&out, '#');
            continue;
        }
        sb_int(&out, node->val);
        stack[size++] = node->right;
        stack[size++] = node->left;
    }
    free(stack);
    return sb_take(&out);
}

/* Reads one value and moves data to the next one; '#' gives NULL. */
static TreeNode *next_node(const char **data) {
    char *end = (char *)*data + 1;
    TreeNode *node = **data == '#' ? NULL : tree_node((int)strtol(*data, &end, 10), NULL, NULL);
    *data = *end == ',' ? end + 1 : end;
    return node;
}

TreeNode *deserialize(const char *data) {
    TreeNode **open = xmalloc((strlen(data) + 1) * sizeof *open); /* nodes without a right child yet */
    int size = 0;
    TreeNode *root = next_node(&data);
    if (root) open[size++] = root;
    bool left = true;
    while (*data) {
        TreeNode *node = next_node(&data);
        if (left) open[size - 1]->left = node;
        else open[--size]->right = node;
        if (node) open[size++] = node;
        left = node != NULL;
    }
    free(open);
    return root;
}
