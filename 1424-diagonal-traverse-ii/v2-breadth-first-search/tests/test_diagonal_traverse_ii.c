#include "diagonal_traverse_ii.h"
#include "vec.h"
#include "test.h"

#define ROW(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {ROW(1, 2, 3), ROW(4, 5, 6), ROW(7, 8, 9)};
    CHECK_VEC("[1,4,2,7,5,3,8,6,9]", find_diagonal_order(one, 3));
    Vec two[] = {ROW(1, 2, 3, 4, 5), ROW(6, 7), ROW(8), ROW(9, 10, 11), ROW(12, 13, 14, 15, 16)};
    CHECK_VEC("[1,6,2,8,7,3,9,4,12,10,5,13,11,14,15,16]", find_diagonal_order(two, 5));
    CHECK_VEC("[1,2,3]", find_diagonal_order(one, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
