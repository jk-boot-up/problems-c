#include "three_sum.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2_ANY("[[-1,-1,2],[-1,0,1]]", three_sum(INTS(-1, 0, 1, 2, -1, -4)));
}

TEST(none) {
    CHECK_VEC2("[]", three_sum(INTS(0, 1, 1)));
}

TEST(zeros) {
    CHECK_VEC2("[[0,0,0]]", three_sum(INTS(0, 0, 0, 0)));
}

int main(void) {
    RUN(example1);
    RUN(none);
    RUN(zeros);
    return test_failures != 0;
}
