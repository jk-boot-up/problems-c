#include "minimum_abs_difference.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2("[[1,2],[2,3],[3,4]]", minimum_abs_difference(INTS(4, 2, 1, 3)));
    CHECK_VEC2("[[1,3]]", minimum_abs_difference(INTS(1, 3, 6, 10, 15)));
    CHECK_VEC2("[[-14,-10],[19,23],[23,27]]", minimum_abs_difference(INTS(3, 8, -10, 23, 19, -4, -14, 27)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
