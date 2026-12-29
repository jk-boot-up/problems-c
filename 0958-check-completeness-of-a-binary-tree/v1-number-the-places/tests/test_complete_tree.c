#include "complete_tree.h"
#include "tree_node.h"
#include "test.h"

static void check(bool expected, TreeNode *root) {
    CHECK(is_complete_tree(root) == expected);
    tree_free(root);
}

TEST(examples) {
    check(true, TREE(1, 2, 3, 4, 5, 6));
    check(false, TREE(1, 2, 3, 4, 5, NIL, 7));
    check(true, TREE(1));
    check(false, TREE(1, NIL, 2));
    check(false, TREE(1, 2, 3, NIL, NIL, 4, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
