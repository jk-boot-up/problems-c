#include "cousins_in_tree.h"
#include "tree_node.h"
#include "test.h"

static void check(bool expected, TreeNode *root, int x, int y) {
    CHECK(is_cousins(root, x, y) == expected);
    tree_free(root);
}

TEST(examples) {
    check(false, TREE(1, 2, 3, 4), 4, 3);
    check(true, TREE(1, 2, 3, NIL, 4, NIL, 5), 5, 4);
    check(false, TREE(1, 2, 3, NIL, 4), 2, 3);
    check(false, TREE(1, 2), 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
