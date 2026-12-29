#include "sum_root_to_leaf.h"
#include "tree_node.h"
#include "test.h"

static int sum_and_free(TreeNode *root) {
    int sum = sum_numbers(root);
    tree_free(root);
    return sum;
}

TEST(small) {
    CHECK_INT(25, sum_and_free(TREE(1, 2, 3)));
}

TEST(example2) {
    CHECK_INT(1026, sum_and_free(TREE(4, 9, 0, 5, 1)));
}

TEST(single) {
    CHECK_INT(7, sum_and_free(TREE(7)));
}

int main(void) {
    RUN(small);
    RUN(example2);
    RUN(single);
    return test_failures != 0;
}
