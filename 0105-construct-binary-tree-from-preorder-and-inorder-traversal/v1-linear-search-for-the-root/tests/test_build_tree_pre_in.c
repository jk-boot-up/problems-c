#include "build_tree_pre_in.h"
#include "test.h"

TEST(example1) {
    CHECK_TREE("[3,9,20,null,null,15,7]", build_tree((int[]){3, 9, 20, 15, 7}, (int[]){9, 3, 15, 20, 7}, 5));
}

TEST(single) {
    CHECK_TREE("[-1]", build_tree((int[]){-1}, (int[]){-1}, 1));
}

TEST(left_chain) {
    CHECK_TREE("[3,2,null,1]", build_tree((int[]){3, 2, 1}, (int[]){1, 2, 3}, 3));
}

int main(void) {
    RUN(example1);
    RUN(single);
    RUN(left_chain);
    return test_failures != 0;
}
