#include "sliding_window_maximum.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    CHECK_VEC("[3,3,5,5,6,7]", max_sliding_window(INTS(1, 3, -1, -3, 5, 3, 6, 7), 3));
}

TEST(k_one) {
    CHECK_VEC("[1]", max_sliding_window(INTS(1), 1));
}

TEST(decreasing) {
    CHECK_VEC("[5,4,3]", max_sliding_window(INTS(5, 4, 3, 2, 1), 3));
}

int main(void) {
    RUN(example);
    RUN(k_one);
    RUN(decreasing);
    return test_failures != 0;
}
