#include "binary_tree_paths.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

typedef struct {
    const TreeNode *node;
    char *text; /* the way to this node */
} Entry;

/* Returns the entry of a child: its way is the one of its parent and one more value. */
static Entry child_entry(const TreeNode *child, const char *before) {
    StrBuf text = {0};
    sb_str(&text, before);
    sb_str(&text, "->");
    sb_int(&text, child->val);
    return (Entry){child, sb_take(&text)};
}

StrVec binary_tree_paths(const TreeNode *root) {
    StrVec out = {0};
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    StrBuf first = {0};
    sb_int(&first, root->val);
    stack[size++] = (Entry){root, sb_take(&first)};
    while (size > 0) {
        Entry e = stack[--size];
        const TreeNode *left = e.node->left, *right = e.node->right;
        if (right) stack[size++] = child_entry(right, e.text);
        if (left) stack[size++] = child_entry(left, e.text);
        if (left || right) free(e.text);
        else strvec_push(&out, e.text);
    }
    free(stack);
    return out;
}
