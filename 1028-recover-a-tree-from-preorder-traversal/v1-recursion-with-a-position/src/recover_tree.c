#include "recover_tree.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "tree_node.h"

/* Reads the subtree at *at if its root has this depth; *at moves behind it. */
static TreeNode *read_tree(const char **at, int depth) {
    int dashes = (int)strspn(*at, "-");
    if (dashes != depth || !**at) return NULL;
    *at += dashes;
    int value = 0;
    while (isdigit((unsigned char)**at)) value = 10 * value + *(*at)++ - '0';
    TreeNode *node = tree_node(value, NULL, NULL);
    node->left = read_tree(at, depth + 1);
    node->right = read_tree(at, depth + 1);
    return node;
}

TreeNode *recover_from_preorder(const char *traversal) { return read_tree(&traversal, 0); }
