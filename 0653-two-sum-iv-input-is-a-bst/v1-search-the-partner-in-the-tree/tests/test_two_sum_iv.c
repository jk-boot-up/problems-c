#include "two_sum_iv.h"
#include "tree_node.h"
#include "test.h"

static bool find_and_free(TreeNode *root, int k) {
    bool result = find_target(root, k);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK(find_and_free(TREE(5, 3, 6, 2, 4, NIL, 7), 9));
    CHECK(!find_and_free(TREE(5, 3, 6, 2, 4, NIL, 7), 28));
    CHECK(!find_and_free(TREE(1), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
