#include "recover_tree.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[1,2,5,3,4,6,7]", recover_from_preorder("1-2--3--4-5--6--7"));
    CHECK_TREE("[1,2,5,3,null,6,null,4,null,7]", recover_from_preorder("1-2--3---4-5--6---7"));
    CHECK_TREE("[1,401,null,349,88,90]", recover_from_preorder("1-401--349---90--88"));
    CHECK_TREE("[9]", recover_from_preorder("9"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
