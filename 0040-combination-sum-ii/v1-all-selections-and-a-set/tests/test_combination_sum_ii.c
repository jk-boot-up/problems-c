#include "combination_sum_ii.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC2("[[1,1,6],[1,2,5],[1,7],[2,6]]", combination_sum2(INTS(10, 1, 2, 7, 6, 1, 5), 8));
}

TEST(example2) {
    CHECK_VEC2("[[1,2,2],[5]]", combination_sum2(INTS(2, 5, 2, 1, 2), 5));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    return test_failures != 0;
}
