#include "longest_zig_zag.h"

#include "tree_node.h"
#include "util.h"

/* left: length of a zigzag that arrived here by a left move; right: by a right move. */
static void dfs(const TreeNode *n, int left, int right, int *best) {
    if (!n) return;
    *best = imax(*best, imax(left, right));
    dfs(n->left, right + 1, 0, best);
    dfs(n->right, 0, left + 1, best);
}

int longest_zigzag(const TreeNode *root) {
    int best = 0;
    dfs(root, 0, 0, &best);
    return best;
}
