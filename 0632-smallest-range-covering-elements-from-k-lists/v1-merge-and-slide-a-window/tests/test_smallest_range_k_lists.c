#include "smallest_range_k_lists.h"
#include "vec.h"
#include "test.h"

#define LISTED(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    int range[2];
    Vec one[] = {LISTED(4, 10, 15, 24, 26), LISTED(0, 9, 12, 20), LISTED(5, 18, 22, 30)};
    smallest_range(one, 3, range);
    CHECK_ARR(range, 2, 20, 24);
    Vec two[] = {LISTED(1, 2, 3), LISTED(1, 2, 3), LISTED(1, 2, 3)};
    smallest_range(two, 3, range);
    CHECK_ARR(range, 2, 1, 1);
    Vec three[] = {LISTED(7)}, four[] = {LISTED(1, 3), LISTED(10, 20)};
    smallest_range(three, 1, range);
    CHECK_ARR(range, 2, 7, 7);
    smallest_range(four, 2, range);
    CHECK_ARR(range, 2, 3, 10);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
