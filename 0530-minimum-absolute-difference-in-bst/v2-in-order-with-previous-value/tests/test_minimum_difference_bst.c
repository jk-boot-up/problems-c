#include "minimum_difference_bst.h"
#include "tree_node.h"
#include "test.h"

static int difference_and_free(TreeNode *root) {
    int difference = get_minimum_difference(root);
    tree_free(root);
    return difference;
}

TEST(example1) {
    CHECK_INT(1, difference_and_free(TREE(4, 2, 6, 1, 3)));
}

TEST(example2) {
    CHECK_INT(1, difference_and_free(TREE(1, 0, 48, NIL, NIL, 12, 49)));
}

TEST(two_nodes) {
    CHECK_INT(7, difference_and_free(TREE(10, 3)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(two_nodes);
    return test_failures != 0;
}
