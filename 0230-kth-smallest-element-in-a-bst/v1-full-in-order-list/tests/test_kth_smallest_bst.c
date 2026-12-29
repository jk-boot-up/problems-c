#include "kth_smallest_bst.h"
#include "tree_node.h"
#include "test.h"

static int kth_and_free(TreeNode *root, int k) {
    int kth = kth_smallest(root, k);
    tree_free(root);
    return kth;
}

TEST(first) {
    CHECK_INT(1, kth_and_free(TREE(3, 1, 4, NIL, 2), 1));
}

TEST(third) {
    CHECK_INT(3, kth_and_free(TREE(5, 3, 6, 2, 4, NIL, NIL, 1), 3));
}

TEST(largest) {
    CHECK_INT(6, kth_and_free(TREE(5, 3, 6, 2, 4, NIL, NIL, 1), 6));
}

int main(void) {
    RUN(first);
    RUN(third);
    RUN(largest);
    return test_failures != 0;
}
