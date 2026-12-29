#include "unique_bs_ts_ii.h"
#include "tree_node.h"
#include "test.h"

TEST(three) {
    const char *expected[] = {"[1,null,2,null,3]", "[1,null,3,2]", "[2,1,3]", "[3,1,null,null,2]", "[3,2,null,1]"};
    int count, found[5] = {0};
    TreeNode **trees = generate_trees(3, &count);
    CHECK_INT(5, count);
    for (int i = 0; i < count; i++) {
        /* the shape follows from the root and its neighbours */
        const TreeNode *t = trees[i];
        int shape = t->val == 2 ? 2 : t->val == 1 ? (t->right->left ? 1 : 0) : t->left->right ? 3 : 4;
        found[shape]++;
        CHECK_TREE(expected[shape], trees[i]);
    }
    CHECK_ARR(found, 5, 1, 1, 1, 1, 1);
    free(trees);
}

TEST(catalan_counts) {
    int expected[] = {0, 1, 2, 5, 14, 42};
    for (int n = 1; n <= 5; n++) {
        int count;
        TreeNode **trees = generate_trees(n, &count);
        CHECK_INT(expected[n], count);
        for (int i = 0; i < count; i++) tree_free(trees[i]);
        free(trees);
    }
}

int main(void) {
    RUN(three);
    RUN(catalan_counts);
    return test_failures != 0;
}
