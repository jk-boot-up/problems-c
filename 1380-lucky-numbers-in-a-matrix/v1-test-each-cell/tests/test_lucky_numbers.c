#include "lucky_numbers.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[15]", lucky_numbers(GRID(3, {3, 7, 8}, {9, 11, 13}, {15, 16, 17})));
    CHECK_VEC("[12]", lucky_numbers(GRID(4, {1, 10, 4, 2}, {9, 3, 8, 7}, {15, 16, 17, 12})));
    CHECK_VEC("[7]", lucky_numbers(GRID(2, {7, 8}, {1, 2})));
    CHECK_VEC("[]", lucky_numbers(GRID(2, {1, 4}, {3, 2})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
