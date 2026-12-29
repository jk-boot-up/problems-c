#include "maximum_binary_tree.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[6,3,5,null,2,0,null,null,1]", construct_maximum_binary_tree(INTS(3, 2, 1, 6, 0, 5)));
    CHECK_TREE("[3,null,2,null,1]", construct_maximum_binary_tree(INTS(3, 2, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
