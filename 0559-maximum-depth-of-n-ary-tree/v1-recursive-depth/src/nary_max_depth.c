#include "nary_max_depth.h"

#include "util.h"

int max_depth(const Node *root) {
    if (!root) return 0;
    int deepest = 0;
    for (int i = 0; i < root->count; i++) deepest = imax(deepest, max_depth(&root->children[i]));
    return deepest + 1;
}
