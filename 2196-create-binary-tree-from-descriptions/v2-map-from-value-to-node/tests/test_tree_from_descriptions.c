#include "tree_from_descriptions.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[50,20,80,15,17,19]",
               create_binary_tree(ROWS(3, {20, 15, 1}, {20, 17, 0}, {50, 20, 1}, {50, 80, 0}, {80, 19, 1})));
    CHECK_TREE("[1,2,null,null,3,4]", create_binary_tree(ROWS(3, {1, 2, 1}, {2, 3, 0}, {3, 4, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
