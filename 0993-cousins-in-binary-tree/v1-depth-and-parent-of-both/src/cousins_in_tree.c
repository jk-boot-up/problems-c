#include "cousins_in_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"

typedef struct {
    const TreeNode *parent;
    int depth;
} Place;

static void search(const TreeNode *t, const TreeNode *parent, int depth, int x, int y, Place *px, Place *py) {
    if (!t) return;
    if (t->val == x) *px = (Place){parent, depth};
    if (t->val == y) *py = (Place){parent, depth};
    search(t->left, t, depth + 1, x, y, px, py);
    search(t->right, t, depth + 1, x, y, px, py);
}

bool is_cousins(const TreeNode *root, int x, int y) {
    Place px = {0}, py = {0};
    search(root, NULL, 0, x, y, &px, &py);
    return px.depth == py.depth && px.parent != py.parent;
}
