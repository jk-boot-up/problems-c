#include "build_tree_in_post.h"
#include "test.h"

TEST(example1) {
    CHECK_TREE("[3,9,20,null,null,15,7]", build_tree((int[]){9, 3, 15, 20, 7}, (int[]){9, 15, 7, 20, 3}, 5));
}

TEST(single) {
    CHECK_TREE("[-1]", build_tree((int[]){-1}, (int[]){-1}, 1));
}

TEST(right_chain) {
    CHECK_TREE("[1,null,2,null,3]", build_tree((int[]){1, 2, 3}, (int[]){3, 2, 1}, 3));
}

int main(void) {
    RUN(example1);
    RUN(single);
    RUN(right_chain);
    return test_failures != 0;
}
