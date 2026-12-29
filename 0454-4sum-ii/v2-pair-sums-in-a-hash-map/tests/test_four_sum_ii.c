#include "four_sum_ii.h"
#include "test.h"

TEST(examples) {
    int zeros[] = {0, 0}, one[] = {1};
    CHECK_INT(2, four_sum_count((int[]){1, 2}, (int[]){-2, -1}, (int[]){-1, 2}, (int[]){0, 2}, 2));
    CHECK_INT(1, four_sum_count(zeros, zeros, zeros, zeros, 1));
    CHECK_INT(16, four_sum_count(zeros, zeros, zeros, zeros, 2));
    CHECK_INT(0, four_sum_count(one, one, one, one, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
