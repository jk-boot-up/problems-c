#include "four_sum.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2("[[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]", four_sum(INTS(1, 0, -1, 0, -2, 2), 0));
    CHECK_VEC2("[[2,2,2,2]]", four_sum(INTS(2, 2, 2, 2, 2), 8));
}

TEST(overflow) {
    CHECK_VEC2("[]", four_sum(INTS(1000000000, 1000000000, 1000000000, 1000000000), -294967296));
}

int main(void) {
    RUN(examples);
    RUN(overflow);
    return test_failures != 0;
}
