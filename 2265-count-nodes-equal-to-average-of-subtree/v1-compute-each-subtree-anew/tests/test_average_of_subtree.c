#include "average_of_subtree.h"
#include "tree_node.h"
#include "test.h"

static void check(int expected, TreeNode *root) {
    CHECK_INT(expected, average_of_subtree(root));
    tree_free(root);
}

TEST(examples) {
    check(5, TREE(4, 8, 5, 0, 1, NIL, 6));
    check(1, TREE(1));
    check(1, TREE(1, NIL, 3, NIL, 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
