#include "merge_two_binary_trees.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[3,4,5,5,4,null,7]", merge_trees(TREE(1, 3, 2, 5), TREE(2, 1, 3, NIL, 4, NIL, 7)));
    CHECK_TREE("[2,2]", merge_trees(TREE(1), TREE(1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
