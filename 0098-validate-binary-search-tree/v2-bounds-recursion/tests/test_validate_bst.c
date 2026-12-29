#include "validate_bst.h"
#include "tree_node.h"
#include "test.h"

static bool valid_and_free(TreeNode *root) {
    bool valid = is_valid_bst(root);
    tree_free(root);
    return valid;
}

TEST(valid) {
    CHECK(valid_and_free(TREE(2, 1, 3)));
}

TEST(deep_violation) {
    CHECK(!valid_and_free(TREE(5, 1, 4, NIL, NIL, 3, 6)));
    CHECK(!valid_and_free(TREE(5, 4, 6, NIL, NIL, 3, 7)));
}

TEST(duplicates_and_extremes) {
    CHECK(!valid_and_free(TREE(2, 2, 2)));
    CHECK(valid_and_free(TREE(2147483647)));
}

int main(void) {
    RUN(valid);
    RUN(deep_violation);
    RUN(duplicates_and_extremes);
    return test_failures != 0;
}
