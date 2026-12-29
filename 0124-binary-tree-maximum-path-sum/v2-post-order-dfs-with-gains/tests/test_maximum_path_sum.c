#include "maximum_path_sum.h"
#include "tree_node.h"
#include "test.h"

static int max_and_free(TreeNode *root) {
    int max = max_path_sum(root);
    tree_free(root);
    return max;
}

TEST(small) {
    CHECK_INT(6, max_and_free(TREE(1, 2, 3)));
}

TEST(avoids_root) {
    CHECK_INT(42, max_and_free(TREE(-10, 9, 20, NIL, NIL, 15, 7)));
}

TEST(all_negative) {
    CHECK_INT(-3, max_and_free(TREE(-3)));
    CHECK_INT(-1, max_and_free(TREE(-2, -1)));
}

int main(void) {
    RUN(small);
    RUN(avoids_root);
    RUN(all_negative);
    return test_failures != 0;
}
