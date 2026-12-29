#include "flowers_in_full_bloom.h"
#include "test.h"

TEST(examples) {
    int answer[4];
    full_bloom_flowers(ROWS(2, {1, 6}, {3, 7}, {9, 12}, {4, 13}), INTS(2, 3, 7, 11), answer);
    CHECK_ARR(answer, 4, 1, 2, 2, 2);
    full_bloom_flowers(ROWS(2, {1, 10}, {3, 3}), INTS(3, 3, 2), answer);
    CHECK_ARR(answer, 3, 2, 2, 1);
    full_bloom_flowers(ROWS(2, {5, 6}), INTS(4, 5, 6, 7), answer);
    CHECK_ARR(answer, 4, 0, 1, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
