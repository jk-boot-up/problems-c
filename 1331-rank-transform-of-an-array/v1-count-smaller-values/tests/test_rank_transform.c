#include "rank_transform.h"
#include "test.h"

TEST(examples) {
    int out[9];
    array_rank_transform(INTS(40, 10, 20, 30), out);
    CHECK_ARR(out, 4, 4, 1, 2, 3);
    array_rank_transform(INTS(100, 100, 100), out);
    CHECK_ARR(out, 3, 1, 1, 1);
    array_rank_transform(INTS(37, 12, 28, 9, 100, 56, 80, 5, 12), out);
    CHECK_ARR(out, 9, 5, 3, 4, 2, 8, 6, 7, 1, 3);
    array_rank_transform(NULL, 0, out);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
