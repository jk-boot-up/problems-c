#include "subsets.h"
#include "vec.h"
#include "test.h"

TEST(three) {
    CHECK_VEC2_ANY("[[],[1],[1,2],[1,2,3],[1,3],[2],[2,3],[3]]", subsets(INTS(1, 2, 3)));
}

TEST(single) {
    CHECK_VEC2("[[],[0]]", subsets(INTS(0)));
}

int main(void) {
    RUN(three);
    RUN(single);
    return test_failures != 0;
}
