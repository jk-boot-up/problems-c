#include "codec.h"

#include <stdlib.h>

#include "tree_node.h"
#include "vec.h"

static void write(const TreeNode *n, StrBuf *out) {
    if (out->len > 0) sb_char(out, ',');
    if (!n) {
        sb_char(out, '#');
        return;
    }
    sb_int(out, n->val);
    write(n->left, out);
    write(n->right, out);
}

char *serialize(const TreeNode *root) {
    StrBuf out = {0};
    write(root, &out);
    return sb_take(&out);
}

/* Reads one tree and moves data behind it. */
static TreeNode *build(const char **data) {
    if (**data == ',') ++*data;
    if (**data == '#') {
        ++*data;
        return NULL;
    }
    char *end;
    TreeNode *n = tree_node((int)strtol(*data, &end, 10), NULL, NULL);
    *data = end;
    n->left = build(data);
    n->right = build(data);
    return n;
}

TreeNode *deserialize(const char *data) {
    return build(&data);
}
