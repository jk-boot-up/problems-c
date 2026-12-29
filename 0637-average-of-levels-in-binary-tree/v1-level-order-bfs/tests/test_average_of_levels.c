#include "average_of_levels.h"
#include "tree_node.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    int n;
    double *out = average_of_levels(root, &n);
    CHECK_INT(3, n);
    CHECK_NEAR(3.0, out[0]);
    CHECK_NEAR(14.5, out[1]);
    CHECK_NEAR(11.0, out[2]);
    free(out);
    tree_free(root);
}

TEST(no_overflow) {
    TreeNode *root = TREE(2147483647, 2147483647, 2147483647);
    int n;
    double *out = average_of_levels(root, &n);
    CHECK_INT(2, n);
    CHECK_NEAR(2147483647.0, out[1]);
    free(out);
    tree_free(root);
}

int main(void) {
    RUN(example);
    RUN(no_overflow);
    return test_failures != 0;
}
