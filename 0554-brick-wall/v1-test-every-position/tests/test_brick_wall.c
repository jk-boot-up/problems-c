#include "brick_wall.h"
#include "vec.h"
#include "test.h"

#define ROW(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {ROW(1, 2, 2, 1), ROW(3, 1, 2), ROW(1, 3, 2), ROW(2, 4), ROW(3, 1, 2), ROW(1, 3, 1, 1)};
    CHECK_INT(2, least_bricks(one, 6));
    Vec two[] = {ROW(1), ROW(1), ROW(1)};
    CHECK_INT(3, least_bricks(two, 3));
    Vec three[] = {ROW(1, 1), ROW(1, 1)};
    CHECK_INT(0, least_bricks(three, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
