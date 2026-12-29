#include "lowest_common_ancestor.h"
#include "tree_node.h"
#include "test.h"

static int ancestor_of(int p, int q) {
    TreeNode *root = TREE(3, 5, 1, 6, 2, 0, 8, NIL, NIL, 7, 4);
    int val = lowest_common_ancestor(root, tree_find(root, p), tree_find(root, q))->val;
    tree_free(root);
    return val;
}

TEST(different_sides) {
    CHECK_INT(3, ancestor_of(5, 1));
}

TEST(ancestor_of_itself) {
    CHECK_INT(5, ancestor_of(5, 4));
}

TEST(deep_pair) {
    CHECK_INT(2, ancestor_of(7, 4));
}

int main(void) {
    RUN(different_sides);
    RUN(ancestor_of_itself);
    RUN(deep_pair);
    return test_failures != 0;
}
