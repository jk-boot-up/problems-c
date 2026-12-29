#include "univalued_tree.h"
#include "tree_node.h"
#include "test.h"

static void check(bool expected, TreeNode *root) {
    CHECK(is_unival_tree(root) == expected);
    tree_free(root);
}

TEST(examples) {
    check(true, TREE(1, 1, 1, 1, 1, NIL, 1));
    check(false, TREE(2, 2, 2, 5, 2));
    check(true, TREE(3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
