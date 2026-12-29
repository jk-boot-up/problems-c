#include "path_sum.h"
#include "tree_node.h"
#include "test.h"

static bool check_and_free(TreeNode *root, int target_sum) {
    bool found = has_path_sum(root, target_sum);
    tree_free(root);
    return found;
}

TEST(found) {
    CHECK(check_and_free(TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, NIL, 1), 22));
}

TEST(not_found) {
    CHECK(!check_and_free(TREE(1, 2, 3), 5));
}

TEST(empty) {
    CHECK(!has_path_sum(NULL, 0));
}

int main(void) {
    RUN(found);
    RUN(not_found);
    RUN(empty);
    return test_failures != 0;
}
