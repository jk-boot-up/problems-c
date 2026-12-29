#include "leaf_similar_trees.h"
#include "tree_node.h"
#include "test.h"

static bool compare(TreeNode *a, TreeNode *b) {
    bool result = leaf_similar(a, b);
    tree_free(a);
    tree_free(b);
    return result;
}

TEST(examples) {
    CHECK(compare(TREE(3, 5, 1, 6, 2, 9, 8, NIL, NIL, 7, 4),
                  TREE(3, 5, 1, 6, 7, 4, 2, NIL, NIL, NIL, NIL, NIL, NIL, 9, 8)));
    CHECK(!compare(TREE(1, 2, 3), TREE(1, 3, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
