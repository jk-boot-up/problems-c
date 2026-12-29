#include "tree_infection_time.h"
#include "tree_node.h"
#include "test.h"

static int time_and_free(TreeNode *root, int start) {
    int result = amount_of_time(root, start);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, time_and_free(TREE(1, 5, 3, NIL, 4, 10, 6, 9, 2), 3));
    CHECK_INT(0, time_and_free(TREE(1), 1));
    CHECK_INT(3, time_and_free(TREE(1, 2, NIL, 3, NIL, 4), 4));
    CHECK_INT(2, time_and_free(TREE(1, 2, 3), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
