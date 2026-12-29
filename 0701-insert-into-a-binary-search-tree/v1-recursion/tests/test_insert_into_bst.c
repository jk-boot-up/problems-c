#include "insert_into_bst.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[4,2,7,1,3,5]", insert_into_bst(TREE(4, 2, 7, 1, 3), 5));
    CHECK_TREE("[5]", insert_into_bst(NULL, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
