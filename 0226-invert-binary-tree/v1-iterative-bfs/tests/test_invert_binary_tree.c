#include "invert_binary_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(full) {
    CHECK_TREE("[4,7,2,9,6,3,1]", invert_tree(TREE(4, 2, 7, 1, 3, 6, 9)));
}

TEST(small) {
    CHECK_TREE("[2,3,1]", invert_tree(TREE(2, 1, 3)));
}

TEST(empty) {
    CHECK(invert_tree(NULL) == NULL);
}

int main(void) {
    RUN(full);
    RUN(small);
    RUN(empty);
    return test_failures != 0;
}
