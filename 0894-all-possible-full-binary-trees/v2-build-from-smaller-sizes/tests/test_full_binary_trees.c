#include "full_binary_trees.h"
#include "tree_node.h"
#include "test.h"

static void check(int expected, int n) {
    int count;
    TreeNode **trees = all_possible_fbt(n, &count);
    CHECK_INT(expected, count);
    for (int i = 0; i < count; i++) {
        CHECK_INT(n, tree_size(trees[i]));
        if (n == 3) CHECK_TREE("[0,0,0]", trees[i]);
        else tree_free(trees[i]);
    }
    free(trees);
}

TEST(examples) {
    check(5, 7);
    check(1, 3);
    check(0, 4);
    check(1, 1);
    check(429, 15);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
