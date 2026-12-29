#include "count_complete_tree_nodes.h"
#include "tree_node.h"
#include "test.h"

static int count_and_free(TreeNode *root) {
    int count = count_nodes(root);
    tree_free(root);
    return count;
}

TEST(last_level_partial) {
    CHECK_INT(6, count_and_free(TREE(1, 2, 3, 4, 5, 6)));
}

TEST(perfect) {
    CHECK_INT(7, count_and_free(TREE(1, 2, 3, 4, 5, 6, 7)));
}

TEST(empty) {
    CHECK_INT(0, count_nodes(NULL));
}

int main(void) {
    RUN(last_level_partial);
    RUN(perfect);
    RUN(empty);
    return test_failures != 0;
}
