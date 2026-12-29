#include "same_tree.h"
#include "tree_node.h"
#include "test.h"

static bool same_and_free(TreeNode *p, TreeNode *q) {
    bool same = is_same_tree(p, q);
    tree_free(p);
    tree_free(q);
    return same;
}

TEST(same) {
    CHECK(same_and_free(TREE(1, 2, 3), TREE(1, 2, 3)));
}

TEST(different_shape) {
    CHECK(!same_and_free(TREE(1, 2), TREE(1, NIL, 2)));
}

TEST(different_values) {
    CHECK(!same_and_free(TREE(1, 2, 1), TREE(1, 1, 2)));
}

int main(void) {
    RUN(same);
    RUN(different_shape);
    RUN(different_values);
    return test_failures != 0;
}
