#include "bst_from_preorder.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[8,5,10,1,7,null,12]", bst_from_preorder(INTS(8, 5, 1, 7, 10, 12)));
    CHECK_TREE("[1,null,3]", bst_from_preorder(INTS(1, 3)));
    CHECK_TREE("[3,2,null,1]", bst_from_preorder(INTS(3, 2, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
