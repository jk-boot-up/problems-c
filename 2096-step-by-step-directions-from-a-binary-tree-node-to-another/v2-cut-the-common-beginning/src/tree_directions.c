#include "tree_directions.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"
#include "vec.h"

/* Appends the way from node down to the value and returns true, or returns false. */
static bool find(const TreeNode *node, int value, StrBuf *path) {
    if (!node) return false;
    if (node->val == value) return true;
    sb_char(path, 'L');
    if (find(node->left, value, path)) return true;
    path->data[path->len - 1] = 'R';
    if (find(node->right, value, path)) return true;
    path->len--;
    return false;
}

char *get_directions(const TreeNode *root, int start_value, int dest_value) {
    StrBuf to_start = {0}, to_dest = {0};
    find(root, start_value, &to_start);
    find(root, dest_value, &to_dest);
    char *a = sb_take(&to_start), *b = sb_take(&to_dest);
    int common = 0;
    while (a[common] && a[common] == b[common]) common++;
    StrBuf way = {0};
    for (const char *c = a + common; *c; c++) sb_char(&way, 'U');
    sb_str(&way, b + common);
    free(a);
    free(b);
    return sb_take(&way);
}
