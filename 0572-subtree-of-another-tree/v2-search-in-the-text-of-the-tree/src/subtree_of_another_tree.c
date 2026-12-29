#include "subtree_of_another_tree.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "tree_node.h"
#include "vec.h"

/* Writes a comma and the value of each node in preorder, and ",#" for an empty place. */
static void write(const TreeNode *n, StrBuf *text) {
    sb_char(text, ',');
    if (!n) {
        sb_char(text, '#');
        return;
    }
    sb_int(text, n->val);
    write(n->left, text);
    write(n->right, text);
}

bool is_subtree(const TreeNode *root, const TreeNode *sub_root) {
    StrBuf text = {0}, part = {0};
    write(root, &text);
    write(sub_root, &part);
    bool found = strstr(text.data, part.data) != NULL;
    free(text.data);
    free(part.data);
    return found;
}
