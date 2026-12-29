#include "even_odd_tree.h"
#include "tree_node.h"
#include "test.h"

static bool check_and_free(TreeNode *root) {
    bool result = is_even_odd_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK(check_and_free(TREE(1, 10, 4, 3, NIL, 7, 9, 12, 8, 6, NIL, NIL, 2)));
    CHECK(!check_and_free(TREE(5, 4, 2, 3, 3, 7)));
    CHECK(!check_and_free(TREE(5, 9, 1, 3, 5, 7)));
    CHECK(check_and_free(TREE(1)));
    CHECK(check_and_free(TREE(11, 8, 6, 1, 3, 9, 11, 30, 20, 18, 16, 12, 10, 4, 2, 17)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
