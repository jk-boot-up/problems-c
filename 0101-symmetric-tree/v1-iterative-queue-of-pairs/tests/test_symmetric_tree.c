#include "symmetric_tree.h"
#include "tree_node.h"
#include "test.h"

static bool symmetric_and_free(TreeNode *root) {
    bool symmetric = is_symmetric(root);
    tree_free(root);
    return symmetric;
}

TEST(symmetric) {
    CHECK(symmetric_and_free(TREE(1, 2, 2, 3, 4, 4, 3)));
}

TEST(not_symmetric) {
    CHECK(!symmetric_and_free(TREE(1, 2, 2, NIL, 3, NIL, 3)));
}

TEST(single) {
    CHECK(symmetric_and_free(TREE(1)));
}

int main(void) {
    RUN(symmetric);
    RUN(not_symmetric);
    RUN(single);
    return test_failures != 0;
}
